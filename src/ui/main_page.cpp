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
#include <qpushbutton.h>
#include <qregularexpression.h>
#include <qthread.h>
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
    connect(ui_->display_processed_btn, &QPushButton::clicked, video_worker_,
            &VideoWorker::handle_display_prep_img);
    connect(ui_->aruco_detect_btn, &QPushButton::clicked, video_worker_,
            &VideoWorker::handle_run_aruco_detect);
    connect(video_worker_, &VideoWorker::aruco_data_updated, this,
            &MainPage::handle_aruco_data_updated);

    connect(this, &MainPage::set_my_way_params, video_worker_, &VideoWorker::handle_set_params);

    work_thread_->start();
}

void MainPage::init_method_combo() {
    ui_->img_proc_method_combo->addItem("My Way");
    ui_->img_proc_method_combo->addItem("CLAHE");

    connect(this, &MainPage::use_preprocess_method, video_worker_,
            &VideoWorker::handle_use_preprocess_method);
    connect(this, &MainPage::cancel_preprocess_method, video_worker_,
            &VideoWorker::handle_cancel_preprocess_method);
}

MainPage::MainPage(QWidget* parent)
    : QWidget(parent), ui_(std::make_unique<Ui::main_page>()), work_thread_(new QThread(this)),
      video_worker_(new VideoWorker) {
    ui_->setupUi(this);

    // Initialize UI texts
    ui_->webcam_connect_btn->setText("连接视频流");
    ui_->port_input_line->setText("8080");
    ui_->use_img_proc_btn->setText("开启图像处理");
    ui_->display_processed_btn->setText("显示处理后图像");
    ui_->aruco_detect_btn->setText("开启ArUco检测");
    ui_->set_params_btn->setText("设置预处理参数");
    init_method_combo();

    // Add validators to lineEdits
    const QRegularExpression regex("^[0-9a-zA-Z.:]*$");
    const auto* validator = new QRegularExpressionValidator(regex, this);
    ui_->ip_input_line->setValidator(validator);
    ui_->port_input_line->setValidator(validator);

    // Video setup
    init_video_stream();

    // Connnect signals to slots for UI
    connect(ui_->webcam_connect_btn, &QPushButton::clicked, this,
            &MainPage::handle_webcam_connect_btn_checked);
    connect(ui_->use_img_proc_btn, &QPushButton::clicked, this,
            &MainPage::handle_use_img_proc_btn_checked);
    connect(ui_->display_processed_btn, &QPushButton::clicked, this,
            &MainPage::handle_display_processed_btn_checked);
    connect(ui_->aruco_detect_btn, &QPushButton::clicked, this,
            &MainPage::handle_aruco_detect_btn_checked);
    connect(ui_->set_params_btn, &QPushButton::clicked, this,
            &MainPage::handle_set_params_btn_checked);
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

void MainPage::handle_webcam_connect_btn_checked(bool checked) {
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

void MainPage::handle_use_img_proc_btn_checked(bool checked) {
    if (checked) {
        emit use_preprocess_method(ui_->img_proc_method_combo->currentIndex());
        ui_->img_proc_method_combo->setEnabled(false);
        ui_->use_img_proc_btn->setText("关闭图像处理");
    } else {
        emit cancel_preprocess_method();
        ui_->img_proc_method_combo->setEnabled(true);
        ui_->use_img_proc_btn->setText("开启图像处理");
    }
}

void MainPage::handle_display_processed_btn_checked(bool checked) {
    if (checked) {
        ui_->display_processed_btn->setText("显示处理前图像");
    } else {
        ui_->display_processed_btn->setText("显示处理后图像");
        ui_->aruco_id_label->setText("ID: --");
        ui_->distance_label->setText("Distance: -- mm");
        ui_->roll_label->setText("Roll: --");
        ui_->pitch_label->setText("Pitch: --");
        ui_->yaw_label->setText("Yaw: --");
    }
}

void MainPage::handle_aruco_detect_btn_checked(bool checked) {
    if (checked) {
        ui_->aruco_detect_btn->setText("关闭ArUco检测");
    } else {
        ui_->aruco_detect_btn->setText("开启ArUco检测");
    }
}

void MainPage::handle_set_params_btn_checked() {
    set_my_way_params(ui_->ssr_sigma_spinbox->value(), ui_->downsample_factor_spinbox->value(),
                      ui_->clip_normalize_factor_spinbox->value());
    QMessageBox::information(this, "Info", "设置成功");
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
    ui_->fps_label->setText(QString("FPS: %1").arg(fps > 30. ? 30. : fps, 0, 'f', 1));
}

void MainPage::handle_aruco_data_updated(int id, double distance, double roll, double pitch,
                                         double yaw) {
    ui_->aruco_id_label->setText(QString("ID: %1").arg(id));
    ui_->distance_label->setText(QString("Distance: %1 mm").arg(distance, 0, 'f', 1));
    ui_->roll_label->setText(QString("Roll: %1").arg(roll, 0, 'f', 1));
    ui_->pitch_label->setText(QString("Pitch: %1").arg(pitch, 0, 'f', 1));
    ui_->yaw_label->setText(QString("Yaw: %1").arg(yaw, 0, 'f', 1));
}
