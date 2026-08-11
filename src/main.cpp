#include <QApplication>
#include <memory>
#include "MainWindow.h"
#include "JsonComputerRepository.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("LabManager");
    QApplication::setOrganizationName("Paulo");

    // Local JSON persistence for now. Swap this line for an
    // ApiComputerRepository (same IComputerRepository interface) once
    // the NestJS REST API is ready — no other code needs to change.
    auto repository = std::make_unique<JsonComputerRepository>();

    MainWindow window(std::move(repository));
    window.show();

    return app.exec();
}
