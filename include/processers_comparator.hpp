//
// Created by george on 14.05.2026.
//
#pragma once
#include "processer.hpp"

namespace task {

struct processers_comparator {
    bool operator()(const processer*, const processer*) const;
};
}
