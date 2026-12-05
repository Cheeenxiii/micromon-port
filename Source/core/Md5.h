#pragma once

#include <string>

namespace mm
{
// The game's NSString+MD5 category: the MD5 of the UTF-8 bytes as 32 lowercase hex digits.
std::string md5(const std::string& text);
}  // namespace mm
