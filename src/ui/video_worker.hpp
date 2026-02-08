#pragma once

#include <atomic>
#include <deque>
#include <opencv2/core/mat.hpp>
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

    void close_stream();

    void start_working(const QString& stream_url);

    void stop_working();

signals:
    void new_frame_ready(const QImage& frame);
    void stream_error_occur(const QString& err_msg);
    void fps_updated(double fps);

private slots:
    void grab_frame();

private:
    cv::VideoCapture cap_;
    std::atomic<bool> is_working_;
    QTimer* frame_timer_;
    QElapsedTimer fps_timer_;
    std::deque<qint64> frame_times_ns_;
};
