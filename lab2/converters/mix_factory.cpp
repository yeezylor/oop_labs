#include "mix_factory.h"
#include "../core/wav_source.h"
#include "mix_converter.h"
#include "../exceptions/exceptiions.h"

#include <memory>
#include <vector>
#include <string>
#include <stdint.h>	

std::unique_ptr<Base_converter> Mix_factory::create(const std::vector<std::string>& args) const {
	if (args.size() != 2) {
		throw Exception("Неверное количество аргументов");
	}

	auto source = std::make_unique<Wav_source>(args[0]);
	uint64_t start_second = std::stoull(args[1]);
	
	auto converter = std::make_unique<Mix_converter>(start_second, std::move(source));
	return converter;
}
