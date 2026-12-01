#include "noisegate_converter.h"
#include "../exceptions/exceptiions.h"

#include <cmath>
#include <stdexcept>
Noisegate_converter::Noisegate_converter(double threshold, uint64_t window_ms, uint64_t start_second, uint64_t end_second) :
	threshold_(threshold)
{
	if (threshold < 0 || threshold > 1 || !std::isfinite(threshold)) {
		throw "Значение порога некорректное";
	}
	if (window_ms == 0) {
		throw Exception("Некорректная длина окна");
	}
	if (window_ms > UINT64_MAX / 44100) {
		throw Exception("Слишком большая длина окна");
	}
	if (start_second >= end_second) {
		throw Exception("Некорректный интервал");
	}
	if (start_second > UINT64_MAX / 44100) {
		throw Exception("Слишком большое время");
	}
	if (end_second > UINT64_MAX / 44100) {
		throw Exception("Слишком большое время");
	}

	gate_start_ = start_second * 44100;
	gate_end_ = end_second * 44100;
	uint64_t samples = window_ms * 44100 / 1000;

	if (samples > std::numeric_limits<size_t>::max()) {
		throw Exception("Слишком большое окно");
	}

	window_samples_ = static_cast<size_t>(samples);
}

void Noisegate_converter::convert(std::vector<int16_t>& buffer, size_t count, uint64_t start_sample) {
	if (count > buffer.size()) {
		throw Exception("Некорректное количество сэмплов");
	}

	if (UINT64_MAX - count < start_sample) {
		throw Exception("Переполнение буффера");
	}

	uint64_t end_sample = start_sample + count;
	if (start_sample >= gate_end_ || end_sample <= gate_start_) {
		return;
	}

	uint64_t start_process = std::max(start_sample, gate_start_);
	uint64_t end_process = std::min(end_sample, gate_end_);

	size_t begin = static_cast<size_t>(start_process - start_sample);
	size_t end = static_cast<size_t>(end_process - start_sample);

	double threshold_amplitude = threshold_ * 32768.0;
	for (size_t i = begin; i < end; i++) {
		if (window_.size() >= window_samples_) {
			amplitude_sum_ -= window_[0];
			window_.pop_front();
		}
		int32_t amplitude = std::abs(static_cast<int32_t>(buffer[i]));
		window_.push_back(amplitude);
		amplitude_sum_ += amplitude;

		double avg_amplitude = static_cast<double>(amplitude_sum_) / window_.size();
		if (avg_amplitude < threshold_amplitude) {
			buffer[i] = 0;
		}
	}
}