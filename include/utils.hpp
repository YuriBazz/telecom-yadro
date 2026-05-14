//
// Created by george on 14.05.2026.
//
#pragma once
#include <fstream>
#include <filesystem>
#include <exception>
#include <string>
#include "processer.hpp"
#include "detail.hpp"

namespace task {
namespace utils {
    struct parser {
        std::fstream fs;

        parser(const char*);
        parser() = delete;
        parser(const parser&) = delete;
        parser(parser&&) = delete;
        parser &operator=(const parser&) = delete;
        parser &operator=(parser&&) = delete;
        void parse_first_string(uint8_t&, uint8_t&);
        void parse_matrix_string(processer&);
        void parse_processer_string(uint32_t&, processer&);
    };
}
}