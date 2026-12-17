cmake_minimum_required(VERSION 3.28)
project(shop-stock-system LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(shop-stock-system
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    resources.qrc
)

set_target_properties(shop-stock-system PROPERTIES AUTORCC ON)

target_sources(shop-stock-system
    PRIVATE
    FILE_SET CXX_MODULES FILES item.cppm exceptions.cppm inventory.cppm user.cppm userlist.cppm sale.cppm
)

target_link_libraries(shop-stock-system
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS shop-stock-system
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET shop-stock-system
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
