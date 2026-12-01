#pragma once

#include "base_converter.h"
#include <memory>
#include <string>
#include <vector>

class Base_factory {
public:
	virtual ~Base_factory() = default;
	virtual std::unique_ptr<Base_converter> create(const std::vector<std::string> &args) const = 0;
};