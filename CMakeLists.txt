cmake_minimum_required(VERSION 4.1)
project(telecom_2)

set(CMAKE_CXX_STANDARD 20)

add_library(telecom_2_lib STATIC)
target_sources(telecom_2_lib
        PRIVATE
        include/config.hpp
        include/processer.hpp
        include/states.hpp
        include/detail.hpp
        include/factory.hpp
        include/log.hpp
        include/processers_comparator.hpp
        include/log_comparator.hpp
        include/all.hpp
        include/utils.hpp
        ###############
        src/processer.cpp
        src/factory.cpp
        src/log.cpp
        src/processers_comparator.cpp
        src/log_comparator.cpp
        src/utils.cpp
)

target_include_directories(telecom_2_lib PUBLIC include)

add_executable(telecom_2 main.cpp)
target_link_libraries(telecom_2 PRIVATE telecom_2_lib)
