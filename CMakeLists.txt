cmake_minimum_required(VERSION 3.16)
project(LabManager VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/ComputerWidget.cpp
    src/NewRoomDialog.cpp
    src/EditComputerDialog.cpp
    src/JsonComputerRepository.cpp
)

set(HEADERS
    include/Computer.h
    include/Room.h
    include/IComputerRepository.h
    include/MainWindow.h
    include/ComputerWidget.h
    include/NewRoomDialog.h
    include/EditComputerDialog.h
    include/JsonComputerRepository.h
)

add_executable(LabManager ${SOURCES} ${HEADERS})

target_include_directories(LabManager PRIVATE include)
target_link_libraries(LabManager PRIVATE Qt6::Widgets Qt6::Network)
