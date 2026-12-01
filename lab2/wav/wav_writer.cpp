#include "wav_writer.h"
#include "../exceptions/exceptiions.h"

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdint.h>

wav_writer::wav_writer(const std::string& path) : wav_path_(path), wav_stream_(path, std::ios::binary | std::ios::trunc){
	if (!wav_stream_) {
		throw Exception("Не удалось открыть файл" + path);
	}
	write_header(0);
}

wav_writer::~wav_writer() {
	if (!closed_) {
		try {
			close();
		}
		catch (const Exception& e) {
			std::cerr << "Ошибка в деструкторе wav_writer: " << e.what() << '\n';
		}
		catch (...) {}
	}
}

void wav_writer::write16(uint16_t value) {
	uint8_t bytes[2];
	bytes[0] = value & 0xFF;
	bytes[1] = (value >> 8) & 0xFF;
	if (!wav_stream_.write(reinterpret_cast<const char*>(bytes), sizeof(bytes))) {
		throw Exception("Ошибка записи");
	}
}

void wav_writer::write32(uint32_t value) {
	uint8_t bytes[4];
	bytes[0] = value & 0xFF;
	bytes[1] = (value >> 8) & 0xFF;
	bytes[2] = (value >> 16) & 0xFF;
	bytes[3] = (value >> 24) & 0xFF;
	if (!wav_stream_.write(reinterpret_cast<const char*>(bytes), sizeof(bytes))) {
		throw Exception("Ошибка записи");
	}
}

void wav_writer::write_header(uint32_t samples_count) {
	constexpr uint64_t max_samples = (UINT32_MAX - 36ULL) / 2;
	if (samples_count > max_samples) {
		throw Exception("Превышен максимальный размер WAV");
	}

	uint32_t data_size = samples_count * 2;

	wav_stream_.write("RIFF", 4);
	write32(36 + data_size);
	wav_stream_.write("WAVE", 4);

	wav_stream_.write("fmt ", 4);
	write32(16);
	write16(1);
	write16(1);
	write32(44100);
	write32(88200);
	write16(2);
	write16(16);
	wav_stream_.write("data", 4);
	write32(data_size);
}

void wav_writer::write(const std::vector<int16_t>& buf, size_t count) {
	if (closed_) {
		throw Exception("Файл закрыт");
	}
	if (count > buf.size()) {
		throw Exception("Некорректное количетво сэмплов");
	}
	
	constexpr uint64_t max_samples = (UINT32_MAX - 36ULL) / 2;
	if (written_samples_ > max_samples || count > max_samples - written_samples_) {
		throw Exception("WAV слишком большой");
	}

	for (size_t i = 0; i < count; i++) {
		write16(static_cast<uint16_t>(buf[i]));
	}
	written_samples_ += count;
}

void wav_writer::close() {
	if (closed_) {
		return;
	}

	wav_stream_.seekp(0, std::ios::beg);
	if (!wav_stream_) {
		throw Exception("Ошибка перемещения в начало WAV");
	}

	write_header(static_cast<uint32_t>(written_samples_));
	wav_stream_.close();
	if (wav_stream_.fail()) {
		throw Exception("Ошибка закрытия WAV");
	}

	closed_ = true;
}