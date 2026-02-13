#pragma once

#include <memory>
#include <qimage.h>
#include <qobject.h>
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
    void init_method_combo();
    void set_stream_ui();
    void reset_stream_ui();

private slots:
    // UI interaction
    void handle_webcam_connect_btn_checked(bool checked);
    void handle_use_img_proc_btn_checked(bool checked);
    void handle_display_processed_btn_checked(bool checked);
    void handle_aruco_detect_btn_checked(bool checked);
    void handle_set_params_btn_checked();

    // Video stream
    void handle_new_frame_ready(const QImage& frame);
    void handle_stream_error_occur(const QString& err_msg);
    void handle_fps_updated(double fps);
    void handle_aruco_data_updated(int id, double distance, double roll, double pitch, double yaw);

signals:
    // Emit this signal to start video capture
    void start_video_work(const QString& stream_url);
    // Emit this signal to stop video capture
    void stop_video_work();
    // Image preprocess
    void use_preprocess_method(int combo_id);
    void cancel_preprocess_method();
    void set_my_way_params(double ssr_sigma, double downsample_scale_factor,
                           double truncated_factor);

private:
    std::unique_ptr<Ui::main_page> ui_;

    // Video stream
    QThread* work_thread_;
    VideoWorker* video_worker_;
    bool stream_error_shown_{false};
};
