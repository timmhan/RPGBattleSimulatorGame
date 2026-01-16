cmake_minimum_required(VERSION 3.22)

project(screamin_beans VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt auto moc/uic/rcc
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui)

# ---------- Main game executable ----------
qt_add_executable(screamin_beans
    # entry
    main.cpp

    # main window
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    # character select
    characterselect.cpp
    characterselect.h
    characterselect.ui

    # battle screen
    battle.cpp
    battle.h
    battle.ui

    # data / logic
    Character.h
    CharacterFactory.h
    gamemanager.h
    gamemanager.cpp

    # resources
    resources.qrc
)

target_link_libraries(screamin_beans
    PRIVATE
        Qt6::Widgets
        Qt6::Core
        Qt6::Gui
)

# ---------- Unit tests (optional) ----------
option(ENABLE_TESTS "Build unit tests" ON)

if(ENABLE_TESTS)
    include(FetchContent)

    FetchContent_Declare(
      googletest
      URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()

    add_executable(unit_tests
        test_gamemanager.cpp
        test_factories.cpp
        gamemanager.cpp
    )

    target_link_libraries(unit_tests
        PRIVATE
            gtest_main
            gmock_main
            Qt6::Core
            Qt6::Gui
            Qt6::Widgets
    )

endif()
