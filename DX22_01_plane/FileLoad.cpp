#include <windows.h>
#include <fstream>
#include "FileLoad.h"

namespace FileLoad
{
	// .jsonファイル読み込み
	nlohmann::json LoadFileJSON(const std::string filePath)
	{
		std::ifstream file(filePath);	// ファイル

		// ファイルが開けなかった場合、エラーを出す
		if (!file.is_open())
		{
			const std::string errorMessage = "List not found " + filePath;
			MessageBoxA(NULL, errorMessage.c_str(), "Error", MB_OK);
			std::abort();	// 強制停止（現状はこのように処理）
		}

		nlohmann::json json_data;
		try
		{
			json_data = nlohmann::json::parse(file);
		}
		catch (const nlohmann::json::parse_error& error)
		{
			const std::string errorMessage = "JSON parse error: " + std::string(error.what());
			MessageBoxA(NULL, errorMessage.c_str(), "Error", MB_OK);
			std::abort();	// 強制停止（現状はこのように処理）
		}
		return json_data;
	}
}