cmake_minimum_required(VERSION 3.14)
project(ThreadPool VERSION 1.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ThreadPool
    main.cpp
    inputFile.cpp
    inputFile.h
    inputNumber.cpp
    inputNumber.h
)

target_include_directories(ThreadPool PRIVATE ${CMAKE_SOURCE_DIR})

target_link_libraries(ThreadPool
    PRIVATE
)


install(TARGETS ThreadPool
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)