set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

qt_add_executable(Client
    WIN32
    main.cpp
    connectiondialog.h connectiondialog.cpp connectiondialog.ui
    mainwindow.h mainwindow.cpp mainwindow.ui
    mrzform.h mrzform.cpp mrzform.ui
)

set_target_properties(Client
    PROPERTIES
        OUTPUT_NAME CardDataClient
)

target_link_libraries(Client PRIVATE Qt::Widgets Qt::Network)
