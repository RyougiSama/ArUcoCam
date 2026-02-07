#include "main_page.hpp"

#include "ui_main_page.h"

#include <memory>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

MainPage::MainPage(QWidget* parent) : QWidget(parent), ui_(std::make_unique<Ui::main_page>()) {
    ui_->setupUi(this);

    // Initialize UI texts
    ui_->webcam_connect_btn->setText("连接视频流");
    ui_->port_input->setText("8080");

    // Add validators to lineEdits
    const QRegularExpression regex("^[0-9a-zA-Z.:]*$");
    const auto validator = new QRegularExpressionValidator(regex, this);
    ui_->ip_input->setValidator(validator);
    ui_->port_input->setValidator(validator);

    // Connnect signals to slots
    connect(ui_->webcam_connect_btn, &QPushButton::clicked, this,
            &MainPage::on_webcam_connect_btn_toggled);
}

MainPage::~MainPage() = default;

void MainPage::on_webcam_connect_btn_toggled(bool checked) {
    const QString btn_text = checked ? "断开视频流" : "连接视频流";

    ui_->webcam_connect_btn->setText(btn_text);
}
