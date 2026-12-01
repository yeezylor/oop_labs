#pragma once

#include "base_converter.h"
#include "../interfaces/audio_source.h"
#include <memory>

class Mix_converter : public Base_converter {
private:
	uint64_t mix_start_;
	std::unique_ptr<Audio_source> second_source_;
	std::vector<int16_t> second_buf_;

public:
	Mix_converter(uint64_t start_second, std::unique_ptr<Audio_source> second_source);
	void convert(std::vector<int16_t>& buffer, size_t count, uint64_t start_sample) override;
};