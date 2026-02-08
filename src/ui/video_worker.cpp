#include "video_worker.hpp"

#include <opencv2/core/mat.hpp>
#include <optional>
#include <qstring.h>

namespace {
auto mat_to_qimage(const cv::Mat& mat) -> std::optional<QImage> {
    if (mat.type() == CV_8UC1) {
        QImage image(mat.data, mat.cols, mat.rows, static_cast<qsizetype>(mat.step),
                     QImage::Format_Grayscale8);
        return image.copy();
    }
    if (mat.type() == CV_8UC3) {
        QImage image(mat.data, mat.cols, mat.rows, static_cast<qsizetype>(mat.step),
                     QImage::Format_BGR888);
        return image.copy();
    }
    if (mat.type() == CV_8UC4) {
        QImage image(mat.data, mat.cols, mat.rows, static_cast<qsizetype>(mat.step),
                     QImage::Format_RGBA8888);
        return image.copy();
    }

    return std::nullopt;
}
} // namespace

VideoWorker::VideoWorker() : is_working_(false), frame_timer_(new QTimer(this)) {
    frame_timer_->setTimerType(Qt::PreciseTimer);
    frame_timer_->setInterval(1000 / 60);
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

void VideoWorker::grab_frame() {
    if (!is_working_) {
        frame_timer_->stop();
        close_stream();
        return;
    }

    cv::Mat frame;
    cap_ >> frame;
    if (frame.empty()) {
        is_working_ = false;
        frame_timer_->stop();
        close_stream();
        emit stream_error_occur("读取到空帧!");
        return;
    }

    const auto image_opt = mat_to_qimage(frame);
    if (!image_opt) {
        is_working_ = false;
        frame_timer_->stop();
        close_stream();
        frame_times_ns_.clear();
        emit stream_error_occur("无法将该类型转换成QImage!");
        return;
    }

    emit new_frame_ready(image_opt.value());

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