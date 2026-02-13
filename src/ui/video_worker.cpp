#include "video_worker.hpp"

#include "aruco/aruco_detector.hpp"
#include "image_preprocess.hpp"

#include <cstddef>
#include <opencv2/core/mat.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect/aruco_detector.hpp>
#include <optional>
#include <qimage.h>
#include <qstring.h>

namespace {
auto mat_to_qimage(const cv::Mat& mat) -> std::optional<QImage> {
    if (mat.type() == CV_8UC1) {
        const QImage image(mat.data, mat.cols, mat.rows, static_cast<qsizetype>(mat.step),
                           QImage::Format_Grayscale8);
        return image.copy();
    }
    if (mat.type() == CV_8UC3) {
        const QImage image(mat.data, mat.cols, mat.rows, static_cast<qsizetype>(mat.step),
                           QImage::Format_BGR888);
        return image.copy();
    }
    if (mat.type() == CV_8UC4) {
        const QImage image(mat.data, mat.cols, mat.rows, static_cast<qsizetype>(mat.step),
                           QImage::Format_RGBA8888);
        return image.copy();
    }

    return std::nullopt;
}
} // namespace

VideoWorker::VideoWorker()
    : is_working_(false), frame_timer_(new QTimer(this)), display_prep_img_(false),
      aruco_detector_(MyArucoDetector::create_default_detector()), run_aruco_detect_(false) {
    frame_timer_->setTimerType(Qt::PreciseTimer);
    frame_timer_->setInterval(1000 / 60); // Frame refresh interval
    connect(frame_timer_, &QTimer::timeout, this, &VideoWorker::grab_frame);
}

VideoWorker::~VideoWorker() {
    close_stream();
}

void VideoWorker::close_stream() {
    if (cap_.isOpened()) {
        cap_.release();
    }
}

void VideoWorker::start_working(const QString& stream_url) {
    if (cap_.isOpened()) {
        close_stream();
    }

    cap_.open(stream_url.toStdString());
    if (!cap_.isOpened()) {
        emit stream_error_occur("流无法打开!");
        return;
    }

    is_working_ = true;
    if (!fps_timer_.isValid()) {
        fps_timer_.start();
    }
    frame_times_ns_.clear();
    if (!frame_timer_->isActive()) {
        frame_timer_->start();
    }
}

void VideoWorker::stop_working() {
    is_working_ = false;
    if (frame_timer_->isActive()) {
        frame_timer_->stop();
    }
    close_stream();
    frame_times_ns_.clear();
}

void VideoWorker::handle_use_preprocess_method(int combo_id) {
    switch (combo_id) {
        case 0:
            img_prep_.curr_prep_method_ = PreprocessMethod::My_Way;
            break;
        case 1:
            img_prep_.curr_prep_method_ = PreprocessMethod::CLAHE;
            break;
        default:
            break;
    }
}

void VideoWorker::handle_cancel_preprocess_method() {
    img_prep_.curr_prep_method_ = PreprocessMethod::None;
}

void VideoWorker::grab_frame() {
    if (!is_working_) {
        frame_timer_->stop();
        close_stream();
        return;
    }

    cv::Mat raw_frame;
    cap_ >> raw_frame;
    if (raw_frame.empty()) {
        is_working_ = false;
        frame_timer_->stop();
        close_stream();
        emit stream_error_occur("读取到空帧!");
        return;
    }
    // Preprocess input frame
    cv::Mat prep_img;
    cv::cvtColor(raw_frame, prep_img, cv::COLOR_BGR2GRAY);
    prep_img = img_prep_(prep_img);

    // ArUco detection
    if (run_aruco_detect_) {
        const auto [ids, corners_vec] = aruco_detector_.detect(prep_img);
        cv::aruco::drawDetectedMarkers(raw_frame, corners_vec, ids);
        for (size_t i{}; i < ids.size(); ++i) {
            const auto aruco_pos_opt = aruco_detector_.calc_aruco_pose(corners_vec[i]);
            if (!aruco_pos_opt) {
                continue;
            }
            emit aruco_data_updated(ids[i], aruco_pos_opt->distance, aruco_pos_opt->roll,
                                    aruco_pos_opt->pitch, aruco_pos_opt->yaw);

            aruco_detector_.draw_frame_axes(raw_frame, aruco_pos_opt->rvec, aruco_pos_opt->tvec);
            break;
        }
    }

    // Send image to display
    std::optional<QImage> disp_image_opt;

    if (display_prep_img_ && (img_prep_.curr_prep_method_ != PreprocessMethod::None)) {
        disp_image_opt = mat_to_qimage(prep_img);
    } else {
        disp_image_opt = mat_to_qimage(raw_frame);
    }

    if (!disp_image_opt) {
        is_working_ = false;
        frame_timer_->stop();
        close_stream();
        frame_times_ns_.clear();
        emit stream_error_occur("无法将该类型转换成QImage!");
        return;
    }

    emit new_frame_ready(*disp_image_opt);

    // Fps fresh
    const auto now_ns = fps_timer_.nsecsElapsed();
    frame_times_ns_.push_back(now_ns);
    while (frame_times_ns_.size() > 60) {
        frame_times_ns_.pop_front();
    }

    if (frame_times_ns_.size() >= 2) {
        const auto duration_ns = frame_times_ns_.back() - frame_times_ns_.front();
        if (duration_ns > 0) {
            const auto fps = static_cast<double>(frame_times_ns_.size() - 1) * 1e9 /
                             static_cast<double>(duration_ns);
            emit fps_updated(fps);
        }
    }
}