#include "main_page.hpp"

#include "ui_main_page.h"

#include <memory>
#include <opencv2/core/mat.hpp>
#include <optional>
#include <qglobal.h>
#include <qmessagebox.h>
#include <qnamespace.h>
#include <qobject.h>
#include <qpixmap.h>
#include <qregularexpression.h>
#include <qtimer.h>
#include <qvalidator.h>

MainPage::MainPage(QWidget* parent)
    : QWidget(parent), ui_(std::make_unique<Ui::main_page>()), frame_timer_(new QTimer(this)) {
    ui_->setupUi(this);

    // Initialize UI texts
    ui_->webcam_connect_btn->setText("连接视频流");
    ui_->port_input_line->setText("8080");

    // Add validators to lineEdits
    const QRegularExpression regex("^[0-9a-zA-Z.:]*$");
    const auto* validator = new QRegularExpressionValidator(regex, this);
    ui_->ip_input_line->setValidator(validator);
    ui_->port_input_line->setValidator(validator);

    // Video setup
    frame_timer_->setInterval(1000 / display_fps);
    frame_timer_->setTimerType(Qt::PreciseTimer);

    // Connnect signals to slots
    connect(ui_->webcam_connect_btn, &QPushButton::clicked, this,
            &MainPage::on_webcam_connect_btn_toggled);
    connect(frame_timer_, &QTimer::timeout, this, &MainPage::on_video_frame_fresh);
}

MainPage::~MainPage() = default;

auto MainPage::cvmat_to_qpixmap(const cv::Mat& mat) -> std::optional<QPixmap> {
    if (mat.type() == CV_8UC1) {
        QImage image(mat.data, mat.cols, mat.rows, static_cast<qsizetype>(mat.step),
                     QImage::Format_Grayscale8);
        return QPixmap::fromImage(image);
    } else if (mat.type() == CV_8UC3) {
        QImage image(mat.data, mat.cols, mat.rows, static_cast<qsizetype>(mat.step),
                     QImage::Format_BGR888);
        return QPixmap::fromImage(image.rgbSwapped());
    } else if (mat.type() == CV_8UC4) {
        QImage image(mat.data, mat.cols, mat.rows, static_cast<qsizetype>(mat.step),
                     QImage::Format_RGBA8888);
        return QPixmap::fromImage(image);
    }

    return std::nullopt;
}

void MainPage::on_webcam_connect_btn_toggled(bool checked) {
    if (checked) {
        const auto stream_url = QString("http://%1:%2/video")
                                    .arg(ui_->ip_input_line->text())
                                    .arg(ui_->port_input_line->text());
        auto res = video_stream_.open_stream(stream_url.toStdString());

        // Fail in opening stream
        if (!res) {
            QMessageBox::warning(this, "Warn", "Cannot open stream");
            ui_->webcam_connect_btn->setChecked(false);
            return;
        }

        ui_->webcam_connect_btn->setText("断开视频流");
        frame_timer_->start();
    } else {
        frame_timer_->stop();
        ui_->webcam_connect_btn->setText("连接视频流");
        ui_->video_display_label->setText("No Signal");
    }
}

void MainPage::on_video_frame_fresh() {
    auto frame_opt = video_stream_.get_raw_frame();

    if (!frame_opt) {
        frame_timer_->stop();
        ui_->video_display_label->setText("No Signal");
        return;
    }

    auto pixel_opt = cvmat_to_qpixmap(frame_opt.value());
    if (!pixel_opt) {
        frame_timer_->stop();
        ui_->video_display_label->setText("No Signal");
        QMessageBox::warning(this, "Warn", "Cannot convert cv::Mat to QPixMap");
        return;
    }

    const auto pixel = pixel_opt.value().scaled(ui_->video_display_label->size(),
                                                Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui_->video_display_label->setPixmap(pixel);
}
