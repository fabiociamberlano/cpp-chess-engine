#include <QApplication>
#include "MainWindow.h"
#include "ChessBoard.h"


int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    MainWindow* window = new MainWindow();
    window->show();
    window->mainMenu();

    a.exec();

    delete window;

    return EXIT_SUCCESS;
}
