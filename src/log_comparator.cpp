//
// Created by george on 14.05.2026.
//

#include "log_comparator.hpp"
bool task::log_comparator::operator()(const log &l1, const log &l2) const {
    //if (l1.time == l2.time) return  l1.state < l2.state; // вообще, в силу того, как реализован time_stamp, оно даже и не нужно
    //return l1.time < l2.time; // и можно всегда просто сравнивать по стейтам
    return l1.state < l2.state;
}
