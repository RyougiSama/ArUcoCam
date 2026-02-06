#include "ui/main_page.hpp"

#include <QApplication>

auto main(int argc, char** argv) -> int {
    QApplication app(argc, argv);

    MainPage main_page;
    main_page.show();

    return app.exec();
}
