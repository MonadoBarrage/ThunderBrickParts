cmake_minimum_required(VERSION 3.16)

project(ThunderBrick VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Quick Sql)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appThunderBrick
    main.cpp
    database.cpp
    database.hpp
    rapidcsv.h
)

qt_add_qml_module(appThunderBrick
    URI ThunderBrick
    VERSION 1.0
    QML_FILES
        Main.qml
)

set_target_properties(appThunderBrick PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appThunderBrick
    PRIVATE Qt6::Quick
    PRIVATE Qt6::Sql
    PRIVATE sqlite3
)

include(GNUInstallDirs)
install(TARGETS appThunderBrick
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# add_custom_command(
#     TARGET *.cpp
#     COMMAND clang-format -i *.cpp

# )  