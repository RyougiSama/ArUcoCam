#include "main_page.hpp"

#include "ui_main_page.h"
#include "video_worker.hpp"

#include <memory>
#include <qglobal.h>
#include <qimage.h>
#include <qmessagebox.h>
#include <qnamespace.h>
#include <qobject.h>
#include <qpixmap.h>
#include <qregularexpression.h>
#include <qthread.h>
#include <qtimer.h>
#include <qvalidator.h>

void MainPage::init_video_stream() {
    video_worker_->moveToThread(work_thread_);

    connect(work_thread_, &QThread::finished, video_worker_, &VideoWorker::deleteLater);
    connect(this, &MainPage::start_video_work, video_worker_, &VideoWorker::start_working);
    connect(this, &MainPage::stop_video_work, video_worker_, &VideoWorker::stop_working);
    connect(video_worker_, &VideoWorker::new_frame_ready, this, &MainPage::handle_new_frame_ready);
    connect(video_worker_, &VideoWorker::stream_error_occur, this,
            &MainPage::handle_stream_error_occur);
    connect(video_worker_, &VideoWorker::fps_updated, this, &MainPage::handle_fps_updated);

    work_thread_->start();
}

MainPage::MainPage(QWidget* parent)
    : QWidget(parent), ui_(std::make_unique<Ui::main_page>()), work_thread_(new QThread(this)),
      video_worker_(new VideoWorker) {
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
    init_video_stream();

    // Connnect signals to slots
    connect(ui_->webcam_connect_btn, &QPushButton::clicked, this,
            &MainPage::handle_webcam_connect_btn_toggled);
}

MainPage::~MainPage() {
    emit stop_video_work();
    work_thread_->quit();
    work_thread_->wait();
}

void MainPage::set_stream_ui() {
    ui_->webcam_connect_btn->setText("断开视频流");
}

void MainPage::reset_stream_ui() {
    ui_->webcam_connect_btn->setText("连接视频流");
    ui_->webcam_connect_btn->setChecked(false);
    ui_->video_display_label->clear();
    ui_->video_display_label->setText("No Signal");
    ui_->fps_label->setText("FPS: --");
    stream_error_shown_ = false;
}

void MainPage::handle_webcam_connect_btn_toggled(bool checked) {
    if (checked) {
        stream_error_shown_ = false;
        const auto stream_url = QString("http://%1:%2/video")
                                    .arg(ui_->ip_input_line->text())
                                    .arg(ui_->port_input_line->text());

        emit start_video_work(stream_url);
        set_stream_ui();
    } else {
        emit stop_video_work();
        reset_stream_ui();
    }
}

void MainPage::handle_new_frame_ready(const QImage& frame) {
    if (frame.isNull()) {
        emit stop_video_work();
        reset_stream_ui();
        QMessageBox::warning(this, "Warn", "无法将该类型转换成QPixmap!");
        return;
    }

    const auto pixmap = QPixmap::fromImage(frame).scaled(
        ui_->video_display_label->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui_->video_display_label->setPixmap(pixmap);
}

void MainPage::handle_stream_error_occur(const QString& err_msg) {
    if (stream_error_shown_) {
        return;
    }

    stream_error_shown_ = true;
    QMessageBox::warning(this, "Warn", err_msg);
    reset_stream_ui();
}

void MainPage::handle_fps_updated(double fps) {
    ui_->fps_label->setText(QString("FPS: %1").arg(fps, 0, 'f', 1));
}
