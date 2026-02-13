#pragma once

#include "aruco/aruco_detector.hpp"
#include "image_preprocess.hpp"

#include <deque>
#include <opencv2/videoio.hpp>
#include <qelapsedtimer.h>
#include <qimage.h>
#include <qobject.h>
#include <qtimer.h>
#include <qtmetamacros.h>

class VideoWorker : public QObject {
    Q_OBJECT

public:
    VideoWorker();
    ~VideoWorker() override;

public slots:
    void start_working(const QString& stream_url);
    void stop_working();
    void handle_use_preprocess_method(int combo_id);
    void handle_cancel_preprocess_method();
    void handle_display_prep_img(bool display) { display_prep_img_ = display; }
    void handle_run_aruco_detect(bool run) { run_aruco_detect_ = run; }
    void handle_set_params(double ssr_sigma, double downsample_scale_factor,
                           double truncated_factor) {
        img_prep_.my_prep_way_.set_params(ssr_sigma, downsample_scale_factor, truncated_factor);
    }

private:
    void grab_frame();
    void close_stream();

signals:
    void new_frame_ready(const QImage& frame);
    void stream_error_occur(const QString& err_msg);
    void fps_updated(double fps);
    void aruco_data_updated(int id, double distance, double roll, double pitch, double yaw);

private:
    // Video stream
    cv::VideoCapture cap_;
    bool is_working_;
    QTimer* frame_timer_;
    // Fps counter
    QElapsedTimer fps_timer_;
    std::deque<qint64> frame_times_ns_;
    // Image preprocessing
    ImagePreprocess img_prep_;
    bool display_prep_img_;
    // ArUco detection
    MyArucoDetector aruco_detector_;
    bool run_aruco_detect_;
};
