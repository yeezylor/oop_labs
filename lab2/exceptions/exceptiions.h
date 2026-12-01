#pragma once

#include <string>

class Exception {
private :
	std::string msg_;
public:
	explicit Exception(const std::string& message) : msg_(message) {}
	const std::string& what() const {
		return msg_;
	}
};