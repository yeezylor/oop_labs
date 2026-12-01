#pragma once

#include "base_factory.h"
class Noisegate_factory : public Base_factory {
public:
	std::unique_ptr<Base_converter> create(const std::vector<std::string>& args) const override;
};