//
// Created by george on 13.05.2026.
//
#pragma once
#include <cstdint>
#include <map>
#include <vector>
#include <iostream>
#include <algorithm>
#include "processer.hpp"
#include "processers_comparator.hpp"
#include "log_comparator.hpp"
#include "config.hpp"
#include "log.hpp"

namespace task {

class factory {
    std::map<uint64_t, std::vector<processer*>> time_stamps_; // в каждый момент стампов не более чем N -> log N -- что-то сравнимое с O(1)
    std::vector<processer> processers_line_;
    std::vector<processer*> processers_heap_;

public:
    explicit factory(uint8_t);
    factory() = delete;
    factory(const factory&) = delete;
    factory(factory&&) = delete;
    factory &operator=(const factory&) = delete;
    factory &operator=(factory&&) = delete;
    bool finished() const;
    void do_cycle();
    void emplace_processer(processer&&);
    processer &get_processer(uint8_t);
    void init();
};
}
