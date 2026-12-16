#pragma once

#include <iostream>

namespace nc::config
{
struct Config;

void SetConfig(const Config& config);
auto Read(std::istream& stream, const std::filesystem::path& configPath) -> Config;
void Write(std::ostream& stream, const Config& in, bool writeSections = true);
} // namespace nc::config
