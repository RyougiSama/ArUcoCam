#pragma once

#include <memory>
#include <QWidget>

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
    ~MainPage();

private slots:
    void on_webcam_connect_btn_toggled(bool checked);

private:
    std::unique_ptr<Ui::main_page> ui_;
};
