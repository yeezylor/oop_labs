#pragma once

#include "../interfaces/audio_source.h"
#include "../wav/wav_reader.h"

#include <string>

class Wav_source : public Audio_source {
private:
	wav_reader reader_;

public:
	explicit Wav_source(const std::string &path);
	size_t read(std::vector<int16_t>& buf) override;
};