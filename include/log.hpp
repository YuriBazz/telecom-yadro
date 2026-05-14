//
// Created by george on 14.05.2026.
//

#pragma once

#include <ostream>
#include "config.hpp"
#include "states.hpp"

namespace task {

struct log {
    states state{empty};
    uint64_t time = 0;
    uint8_t number = 0, operation = 0, processer = 0;
    uint8_t details_before = config::M + 1;

};

std::ostream &operator<<(std::ostream&, const log&);
}
