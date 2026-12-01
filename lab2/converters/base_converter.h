#pragma once
#include <vector>
#include <stdint.h>
#include <stddef.h>
#include <string>

class Base_converter {
public:
	virtual ~Base_converter() = default;
	virtual void convert(std::vector<int16_t> &buffer, size_t count, uint64_t start_sample) = 0;
};