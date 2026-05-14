//
// Created by george on 14.05.2026.
//
#include "log.hpp"

std::ostream &task::operator<<(std::ostream &os, const log &l) {
    os << state_to_string(l.state) << ' ' << static_cast<int>(l.time) << ' ' << static_cast<int>(l.number) << ' ';
    if (l.operation < config::M - 1) os << static_cast<int>(l.operation) << ' ';
    os << static_cast<int>(l.processer) << ' ';
    if (l.details_before != config::M + 1) os << static_cast<int>(l.details_before);
    return os;
}
