#pragma once

#include <fstream>
#include <string>
#include <vector>
#include <stdint.h>
#include <cstddef>

class wav_reader {
public:
	explicit wav_reader(const std::string &path);
	wav_reader(const wav_reader&) = delete;
	wav_reader& operator=(const wav_reader&) = delete;
	size_t read(std::vector<int16_t> &buf);
	uint32_t total_samples() const;
	
private:
	std::string wav_path_;
	std::ifstream wav_stream_;

	uint32_t samples_left_;
	uint32_t total_samples_;

	std::string readID();
	uint32_t read32();
	uint16_t read16();
};
