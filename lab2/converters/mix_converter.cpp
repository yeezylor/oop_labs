#include "mix_converter.h"
#include "../exceptions/exceptiions.h"

#include <stdexcept>
#include <algorithm>

Mix_converter::Mix_converter(uint64_t start_second, std::unique_ptr<Audio_source> second_source) :
	mix_start_(start_second * 44100),
	second_source_(std::move(second_source)) 
{
	if (!second_source_) {
		throw Exception("Аудиопоток не существует");
	}
	if (mix_start_ / 44100 != start_second) {
		throw Exception("Слишком большое время Mix");
	}
}

void Mix_converter::convert(std::vector<int16_t>& buffer, size_t count, uint64_t start_sample) {
	if (count > buffer.size()) {
		throw Exception("Некорректное количество сэмплов");
	}
	if (count == 0) {
		return;
	}

	if (mix_start_ >= start_sample) {
		uint64_t distance = mix_start_ - start_sample;
		if (distance >= count) {
			return;
		}
	}

	size_t offset = 0;
	if (start_sample < mix_start_) {
		offset = static_cast<size_t>(mix_start_ - start_sample);
	}
	uint64_t mix_samples = count - offset;
	second_buf_.resize(mix_samples);

	size_t second_count = second_source_->read(second_buf_);

	for (size_t i = 0; i < second_count; i++) {
		int32_t sum = static_cast<int32_t>(buffer[offset + i]) + static_cast<int32_t>(second_buf_[i]);
		buffer[offset + i] = static_cast<int16_t>(sum / 2);	
	}
}