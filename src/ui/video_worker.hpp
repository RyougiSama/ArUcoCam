#pragma once

#include "image_preprocess.hpp"

#include <atomic>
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
    ~VideoWorker();

public slots:
    void start_working(const QString& stream_url);
    void stop_working();
    void handle_use_preprocess_method(int combo_id);
    void handle_cancel_preprocess_method();
    void handle_display_prep_img(bool display);

private:
    void grab_frame();
    void close_stream();

signals:
    void new_frame_ready(const QImage& frame);
    void stream_error_occur(const QString& err_msg);
    void fps_updated(double fps);

private:
    // Video stream
    cv::VideoCapture cap_;
    std::atomic<bool> is_working_;
    QTimer* frame_timer_;
    // Fps counter
    QElapsedTimer fps_timer_;
    std::deque<qint64> frame_times_ns_;
    // Image preprocess
    ImagePreprocess img_prep_;
    bool display_prep_img_;
};
