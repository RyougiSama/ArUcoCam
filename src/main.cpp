#include "ui/main_page.hpp"

#include <qapplication.h>

auto main(int argc, char** argv) -> int {
    const QApplication app(argc, argv);

    MainPage main_page;
    main_page.show();

    return QApplication::exec();
}
