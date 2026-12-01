#include "wav_reader.h"	
#include "../exceptions/exceptiions.h"

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <algorithm>

std::string wav_reader::readID() {
	char id[4];
	wav_stream_.read(id, 4);
	if (!wav_stream_) {
		throw Exception(wav_path_ + ": непредвиденное завершение файла");
	}
	return std::string(id, 4);
}

uint32_t wav_reader::read32() {
	uint32_t value = 0;
	uint8_t bytes[4];

	if (!wav_stream_.read(reinterpret_cast<char*>(bytes), sizeof(bytes))) {
		throw Exception("Ошибка чтения");
	}
	value = static_cast<uint32_t>(bytes[0])
		| (static_cast<uint32_t>(bytes[1]) << 8)
		| (static_cast<uint32_t>(bytes[2]) << 16)
		| (static_cast<uint32_t>(bytes[3]) << 24);
	return value;
}

uint16_t wav_reader::read16() {
	uint16_t value = 0;
	uint8_t bytes[2];

	if (!wav_stream_.read(reinterpret_cast<char*>(bytes), sizeof(bytes))) {
		throw Exception("Ошибка чтения");
	}
	value = static_cast<uint16_t>(static_cast<uint16_t>(bytes[0]) | (static_cast<uint16_t>(bytes[1]) << 8));
	return value;
}

wav_reader::wav_reader(const std::string &path) : wav_path_(path), wav_stream_(path, std::ios::binary){
	if (!wav_stream_) {
		throw Exception("Не удалось открыть файл: " + path);
	}

	if (readID() != "RIFF") {
		throw Exception(wav_path_ + " не является wav файлом");
	}
	read32();
	if (readID() != "WAVE") {
		throw Exception(wav_path_ + " не является wav файлом");
	}

	bool fmt_found = false;
	while (true) {
		std::string id = readID();
		uint32_t size = read32();

		if (id == "fmt ") {
			if (size < 16) {
				throw Exception("bad fmt chunk");
			}
			uint16_t format = read16();
			uint16_t channels = read16();
			uint32_t sample_rate = read32();
			uint32_t bytes_per_second = read32();
			uint16_t block_align = read16();
			uint16_t bits_per_sample = read16();

			if (format != 1 || channels != 1 || sample_rate != 44100 || bits_per_sample != 16 || block_align != 2 || bytes_per_second != 88200) {
				throw Exception(path + ": need PCM, mono, 16 bit, 44100 Hz");
			}
			wav_stream_.ignore(size - 16 + size % 2);
			fmt_found = true;
 		}

		else if (id == "data") {
			if (!fmt_found) {
				throw Exception(path + ": data before fmt");
			}
			if (size % 2 != 0) {
				throw Exception(path + ":invalid data size");
			}
			total_samples_ = samples_left_ = size / 2;
			return;
		}
		else {
			wav_stream_.ignore(size + size % 2);
		}
	}
}

size_t wav_reader::read(std::vector<int16_t> &buf) {
	size_t need_read = std::min<size_t>(buf.size(), samples_left_);
	wav_stream_.read(reinterpret_cast<char*>(buf.data()), need_read * sizeof(int16_t));
	std::streamsize read_size = wav_stream_.gcount();
	size_t samples_read = read_size / sizeof(int16_t);
	if (samples_read < need_read) {
		throw Exception("Bad file");
	}
	samples_left_ -= static_cast<uint32_t>(samples_read);
	return samples_read;
}

uint32_t wav_reader::total_samples() const{
	return total_samples_;
}
