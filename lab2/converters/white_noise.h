#pragma once
#include "base_converter.h"
#include <memory>
class white_noise : public Base_converter {
	void convert(std::vector<int16_t>& buffer, size_t count, uint64_t start_sample)
};