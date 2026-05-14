//
// Created by george on 13.05.2026.
//
#pragma once
#include <cstdint>
#include <stdexcept>
#include <string>

namespace task {

enum states : uint8_t{
    /**
     * @brief Сделали переход i -> i + 1 : i <= M - 2
     */
    finish,
    /**
     * @brief Начало обработки
     */
    start,
    /**
     * @brief Постановка в очередь
     */
    wait,
    /**
     * @brief Изделие стало i = M - 1
     */
    ready,

    empty,
};

inline std::string state_to_string(states state) {
    switch (state) {
#define GET_STRING(s) case s: return #s;
        GET_STRING(finish)
        GET_STRING(start)
        GET_STRING(wait)
        GET_STRING(ready)
#undef GET_STRING
    default : throw std::runtime_error("I loving exceptions");
    }
}
}
