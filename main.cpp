#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include "all.hpp"

int main(int argc, char* argv[]) {
    if (argc == 1) {
        std::cerr << "Need to provide path to the input file" << std::endl;
        return 1;
    }


    try {
        task::utils::parser parser(argv[1]);
        parser.parse_first_string(task::config::N, task::config::M);
        task::factory factory(task::config::N);
        for (uint8_t i = 0; i < task::config::N; ++i) {
            task::processer pr(task::config::M, i);
            parser.parse_matrix_string(pr);
            factory.emplace_processer(std::move(pr));
        }

        uint32_t item_count = 0;
        for (uint8_t index = 0; index < task::config::N; ++index) {
            parser.parse_processer_string(item_count, factory.get_processer(index));
        }

        factory.init();

        while (!factory.finished()) {
            factory.do_cycle();
        }
        std::cout << "stop " << task::config::Time << std::endl;
    }catch (const std::exception &ex) {
        std::cerr << ex.what() << std::endl;
        return 1;
    }
}