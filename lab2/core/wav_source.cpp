#include "wav_source.h"

Wav_source::Wav_source(const std::string& path) : reader_(path) {};

size_t Wav_source::read(std::vector<int16_t>& buf) {
	return reader_.read(buf);
}
