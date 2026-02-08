#pragma once

#include <memory>
#include <qimage.h>
#include <qobject.h>
#include <qpixmap.h>
#include <qwidget.h>

// Forward declaration
QT_BEGIN_NAMESPACE
namespace Ui {
class main_page;
} // namespace Ui
QT_END_NAMESPACE

class VideoWorker;

class MainPage : public QWidget {
    Q_OBJECT

public:
    explicit MainPage(QWidget* parent = nullptr);
    ~MainPage() override;

private:
    void init_video_stream();
    void set_stream_ui();
    void reset_stream_ui();

private slots:
    void handle_webcam_connect_btn_toggled(bool checked);
    void handle_new_frame_ready(const QImage& frame);
    void handle_stream_error_occur(const QString& err_msg);
    void handle_fps_updated(double fps);

signals:
    // Emit this signal to start video capture
    void start_video_work(const QString& stream_url);
    // Emit this signal to stop video capture
    void stop_video_work();

private:
    std::unique_ptr<Ui::main_page> ui_;

    // Video stream
    QThread* work_thread_;
    VideoWorker* video_worker_;
    bool stream_error_shown_{false};
};
