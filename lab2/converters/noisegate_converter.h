#pragma once
#include "base_converter.h"

#include <deque>
#include <vector>
#include <stdint.h>

class Noisegate_converter : public Base_converter {
private:
	double threshold_;
	size_t window_samples_;

	uint64_t gate_start_;
	uint64_t gate_end_;

	std::deque<int32_t> window_;
	uint64_t amplitude_sum_ = 0;

public:
	Noisegate_converter(double threshold, uint64_t window_ms, uint64_t start_second, uint64_t end_second);
	void convert(std::vector<int16_t>& buffer, size_t count, uint64_t start_sample) override;
};