#include "mute_factory.h"
#include "../converters/mute_converter.h"
#include "../exceptions/exceptiions.h"

#include <stdexcept>
#include <string>
#include <memory>

std::unique_ptr<Base_converter> Mute_factory::create(const std::vector<std::string>& args) const {
	if (args.size() != 2) {
		throw Exception("Неверное число аргументов");
	}

	uint64_t start = std::stoull(args[0]);
	uint64_t end = std::stoull(args[1]);

	std::unique_ptr<Base_converter> converter = std::make_unique<Mute_converter>(start, end);
	return converter;
}
