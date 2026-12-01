#include "config_parser.h"
#include "../exceptions/exceptiions.h"

#include <memory>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>

Config_parser::Config_parser(Factory_manager& manager) : factory_manager_(manager) {}

std::vector<std::unique_ptr<Base_converter>> Config_parser::parse(const std::string& config_path) const {
	std::ifstream parser(config_path);
	if (!parser.is_open()) {
		throw Exception("Не удалось открыть файл");
	}

	std::vector<std::unique_ptr<Base_converter>> parse_converters;
	std::string line;
	size_t line_number = 0;
	while (std::getline(parser, line)) {
		line_number++;
		size_t comment_pos = line.find("#");
		if (comment_pos != std::string::npos) {
			line.erase(comment_pos);
		}

		std::istringstream stream(line);
		std::string command;
		if (!(stream >> command)) {
			continue;
		}

		std::vector<std::string> args;
		std::string arg;

		while (stream >> arg) {
			args.push_back(arg);
		}

		try {
			parse_converters.push_back(factory_manager_.create(command, args));
		}
		catch (const Exception& e) {
			throw Exception("Ошибка в строке " + std::to_string(line_number) +
				": " + e.what());
		}
		catch (const std::exception& e) {
			throw Exception("Ошибка в строке " + std::to_string(line_number) +	
				": " + e.what());
		}
	}
	return parse_converters;
}