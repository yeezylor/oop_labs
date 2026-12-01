#include "noisegate_factory.h"
#include "noisegate_converter.h"
#include "../exceptions/exceptiions.h"

#include <memory>
#include <string>
#include <stdint.h>

std::unique_ptr<Base_converter> Noisegate_factory::create(const std::vector<std::string>& args) const {
	if (args.size() != 4) {
		throw Exception("Неверное число аргументов");
	}

	double threshold = std::stod(args[0]);
	uint64_t window_ms = std::stoull(args[1]);
	uint64_t start_sec = std::stoull(args[2]);
	uint64_t end_sec = std::stoull(args[3]);

	auto converter = std::make_unique<Noisegate_converter>(threshold, window_ms, start_sec, end_sec);
	return converter;
}