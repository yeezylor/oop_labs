#include "mute_converter.h"
#include "../exceptions/exceptiions.h"

#include <stdexcept>

Mute_converter::Mute_converter(uint64_t start_second, uint64_t end_second) : 
	mute_start_(start_second * 44100), mute_end_(end_second * 44100) {
	if (start_second > end_second) {
		throw Exception("Некорректный интервал конвертирования");
	}
}

void Mute_converter::convert(std::vector<int16_t>& buffer, size_t count, uint64_t start_sample) {
	if (count > buffer.size()) {
		throw Exception("Неверное количество сэмплов");
	}

	for (size_t i = 0; i < count; i++) {
		uint64_t sample_pos = start_sample + i;

		if (sample_pos >= mute_start_ && sample_pos < mute_end_) {
			buffer[i] = 0;
		}
	}
}
