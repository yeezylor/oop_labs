#pragma once

#include <vector>
#include <stdint.h>
#include <stddef.h>

class Audio_source {
public:
	virtual ~Audio_source() = default;
	virtual size_t read(std::vector<int16_t>& buf) = 0;
};