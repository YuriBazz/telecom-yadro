//
// Created by george on 13.05.2026.
//


#include "processer.hpp"

#include "config.hpp"

task::processer::processer(uint8_t M, uint8_t number) : process_time_(M - 1), number_(number) {}



void task::processer::set_process_time(uint8_t index, uint32_t time) {
    process_time_[index] = time;
}

size_t task::processer::current_size() const {
    return details_queue_.size();
}

void task::processer::enqueue(detail detail) {
    wait_time_ += process_time_[detail.current_state];
    details_queue_.emplace(detail);
}

task::detail task::processer::dequeue() {
    detail detail = details_queue_.front();
    details_queue_.pop();
    wait_time_ -= process_time_[detail.current_state];
    return detail;
}

const task::detail &task::processer::top() const {
    return details_queue_.front();
}

uint64_t task::processer::make_stamp() const {
    return config::Time + process_time_[details_queue_.front().current_state];
}

uint32_t task::processer::get_wait_time() const {
    return wait_time_;
}

uint8_t task::processer::get_number() const {
    return number_;
}

bool task::processer::empty() const {
    return details_queue_.empty();
}

