set(CMAKE_INCLUDE_CURRENT_DIR ON)

include(FetchContent)

FetchContent_Declare(QXlsx
    GIT_REPOSITORY https://github.com/QtExcel/QXlsx.git
    GIT_TAG v1.5.0
    SOURCE_SUBDIR QXlsx
)

FetchContent_MakeAvailable(QXlsx)

qt_add_executable(Server
    main.cpp
    engine.h engine.cpp
)

set_target_properties(Server
    PROPERTIES
        OUTPUT_NAME carddatad
)

target_link_libraries(Server PRIVATE Qt::HttpServer QXlsx)
