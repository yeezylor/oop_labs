#pragma once

#include "base_converter.h"

class Mute_converter : public Base_converter {
private:
	uint64_t mute_start_;
	uint64_t mute_end_;
public:
	Mute_converter(uint64_t start_second, uint64_t end_second);
	void convert(std::vector<int16_t>& buffer, size_t count, uint64_t start_sample) override;
};