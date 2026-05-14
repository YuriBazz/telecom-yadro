//
// Created by george on 14.05.2026.
//
#pragma once
#include "detail.hpp"
#include "log.hpp"

namespace task {

struct log_comparator {
    bool operator()(const log&, const log&) const;
};
}
