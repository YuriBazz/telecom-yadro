//
// Created by george on 14.05.2026.
//

#include "utils.hpp"
// Этот файл -- ода ненависти к optional
// Этот файл -- ода неприязни к DRY

task::utils::parser::parser(const char *path) {
    if (!std::filesystem::exists(path)) {
        throw std::runtime_error("File doesn't exist");
    }

    fs = std::fstream(path);
    if (!fs.is_open()) {
        throw std::runtime_error("File could not be opened");
    }
}

void task::utils::parser::parse_first_string(uint8_t &N, uint8_t &M) {
    std::string input;
    std::getline(fs, input);
    //useless mb
    if (fs.fail()) {
        throw std::runtime_error(input);
    }

    std::istringstream is(input);
    int64_t n,m;
    is >> m;
    if (is.fail()) {
        throw std::runtime_error(input);
    }
    is >> n;
    if (is.fail()) {
        throw std::runtime_error(input);
    }
    // bad -- not eof or fail
    if (!is.eof()) {
        throw std::runtime_error(input);
    }

    if (m < 0 || m > 100 || n < 0 || n > 100) {
        throw std::runtime_error(input);
    }
    M = static_cast<uint8_t>(m), N = static_cast<uint8_t>(n);
}

void task::utils::parser::parse_matrix_string(processer &pr) {
    std::string input;
    std::getline(fs, input);

    if (fs.fail()) {
        throw std::runtime_error(input);
    }

    std::istringstream is(input);
    for (uint8_t i = 0; i < config::N; ++i) {
        int64_t t;
        is >> t;
        if (is.fail() || t < 0 || t > 1e4) {
            throw std::runtime_error(input);
        }

        pr.set_process_time(i, static_cast<uint32_t>(t));
    }
    if (!is.eof()) {
        throw std::runtime_error(input);
    }
}

void task::utils::parser::parse_processer_string(uint32_t &counter, processer &pr) {
    std::string input;
    std::getline(fs, input);
    if (fs.fail()) {
        throw std::runtime_error(input);
    }

    std::istringstream is(input);
    int64_t count;
    is >> count;
    if (is.eof() || is.fail() || count < 0) {
        throw std::runtime_error(input);
    }

    for (int32_t i = 0; i < count; ++i) {
        int64_t item;
        is >> item;
        if (is.fail() || item < 0 || item >= config::M) {
            throw std::runtime_error(input);
        }
        pr.enqueue({static_cast<uint8_t>(item), counter++});
    }
}


