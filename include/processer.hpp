//
// Created by george on 13.05.2026.
//
#pragma once
#include <cstdint>
#include <queue>
#include "detail.hpp"
#include "config.hpp"

namespace task {

class processer {
    std::queue<detail> details_queue_;
    std::vector<uint32_t> process_time_;
    uint32_t wait_time_ = 0;
    uint8_t number_ = 0;
    processer() = default;
public:
    processer(uint8_t M, uint8_t number);
    ~processer() = default;
    processer(const processer&) = delete;
    // Вот тут такое жесткое ub будет крыться
    processer(processer&&) noexcept = default;
    processer &operator=(const processer&) = delete;
    processer &operator=(processer&) = default;
    void set_process_time(uint8_t index, uint32_t time);
    size_t current_size() const;
    void enqueue(detail detail); // можно не мувать -- это два примитива
    detail dequeue();
    const detail &top() const;
    uint64_t make_stamp() const;
    uint32_t get_wait_time() const;
    uint8_t get_number() const;
    bool empty() const;

};
}

