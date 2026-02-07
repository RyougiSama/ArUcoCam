#pragma once

#include "video_worker.hpp"

#include <memory>
#include <optional>
#include <qpixmap.h>
#include <qwidget.h>

// Forward declaration
QT_BEGIN_NAMESPACE
namespace Ui {
class main_page;
} // namespace Ui
QT_END_NAMESPACE

class MainPage : public QWidget {
    Q_OBJECT

public:
    explicit MainPage(QWidget* parent = nullptr);
    ~MainPage() override;

    [[nodiscard]]
    static auto cvmat_to_qpixmap(const cv::Mat& mat) -> std::optional<QPixmap>;

private slots:
    void on_webcam_connect_btn_toggled(bool checked);

    // Video stream
    void on_video_frame_fresh();

private:
    std::unique_ptr<Ui::main_page> ui_;

    // Video stream
    QTimer* frame_timer_;
    VideoWorker video_stream_;

    static constexpr int display_fps{30};
};
