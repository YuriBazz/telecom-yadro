//
// Created by george on 14.05.2026.
//

#include "factory.hpp"

task::factory::factory(uint8_t N) : processers_line_(), processers_heap_() {
    processers_heap_.reserve(N);
    processers_line_.reserve(N);
    // с одной стороны, т.к. я подвязываюсь к указателям, то мне опасно иметь мув семантику на процессорах
    // с другой стороны, у меня не будет переаллокаций, так что можно не беспокоиться, но я отдаю себе отчет, что это ужасная уязвимость
}

bool task::factory::finished() const {
    return time_stamps_.empty();
}

void task::factory::do_cycle() {
    auto it = time_stamps_.begin();
    // с них надо снять первые элементы
    auto workers = std::move(it->second);
    config::Time = it->first;
    time_stamps_.erase(it);

    std::vector<log> logs;

    for (auto p_ptr : workers) {
        auto detail_ = p_ptr->dequeue();
        logs.emplace_back(finish, config::Time, detail_.number, detail_.current_state,
            p_ptr->get_number());
        if (!p_ptr->empty()) {
            const detail &d2 = p_ptr->top();
            logs.emplace_back(start, config::Time, d2.number, d2.current_state,
                p_ptr->get_number());
            time_stamps_[p_ptr->make_stamp()].push_back(p_ptr);
        }
        detail_.current_state++;
        if (detail_.current_state == config::M - 1) {
            logs.emplace_back(ready, config::Time, detail_.number, detail_.current_state,
                p_ptr->get_number());
        }else {
            std::pop_heap(processers_heap_.begin(), processers_heap_.end());
            auto to_insert_ptr = processers_heap_.back();
            processers_heap_.pop_back();
            logs.emplace_back(wait, config::Time, detail_.number, detail_.current_state,
                to_insert_ptr->get_number(), to_insert_ptr->current_size());
            to_insert_ptr->enqueue(detail_);
            processers_heap_.push_back(to_insert_ptr);
            std::push_heap(processers_heap_.begin(), processers_heap_.end(), processers_comparator{});
        }
    }

    std::sort(logs.begin(), logs.end(), log_comparator{});
    for (const auto &log : logs) std::cout << log << std::endl;

}

void task::factory::emplace_processer(processer &&pr) {
    processers_line_.emplace_back(std::move(pr));
    processers_heap_.push_back(&processers_line_.back());
}

task::processer& task::factory::get_processer(uint8_t index) {
    return processers_line_[index];
}

void task::factory::init() {
    for (uint8_t i = 0; i < config::N; ++i) {
        time_stamps_[processers_line_[i].make_stamp()].push_back(&processers_line_[i]);
    }
    std::make_heap(processers_heap_.begin(), processers_heap_.end(), processers_comparator{});
    std::vector<log> logs;
    for (auto &ptr : processers_line_) {
        logs.emplace_back(start, config::Time, ptr.top().number, ptr.top().current_state, ptr.get_number());
    }
    std::sort(logs.begin(), logs.end(), log_comparator{});
    for (auto &l : logs) std::cout << l <<std::endl;
}
