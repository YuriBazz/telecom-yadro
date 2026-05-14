//
// Created by george on 14.05.2026.
//

#include "processers_comparator.hpp"
bool task::processers_comparator::operator()(const processer *p1, const processer *p2) const {
    if (p1->get_wait_time() == p2->get_wait_time()) return p1->get_number() > p2->get_number();
    return p1->get_wait_time() > p2->get_wait_time();
}
