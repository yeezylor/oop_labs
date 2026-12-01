#pragma once

#include <iostream>
#include "../interfaces/audio_sink.h"

#include <fstream>
#include <string>
#include <vector>
#include <stdint.h>

class wav_writer : public Audio_sink {
public:
	explicit wav_writer(const std::string& path);
	wav_writer(const wav_writer&) = delete;
	wav_writer& operator=(const wav_writer&) = delete;
	~wav_writer();

	void write(const std::vector<int16_t>& buf, size_t count) override;
	void close() override;

private:
	std::string wav_path_;
	std::ofstream wav_stream_;

	void write32(uint32_t value);
	void write16(uint16_t value);
	void write_header(uint32_t samples_count);

	uint64_t written_samples_ = 0;
	bool closed_ = false;
};
