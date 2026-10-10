#pragma once
#include <iostream>
#include <sstream>
#include "nlohmann/json.hpp"

namespace FileLoad
{
	// .jsonファイル読み込み
	nlohmann::json LoadFileJSON(const std::string filePath);
}