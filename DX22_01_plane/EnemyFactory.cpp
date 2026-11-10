#include "EnemyFactory.h"
#include <fstream>
#include <sstream>

// 読み込み
void EnemyFactory::Load()
{
	std::ifstream file("list/EnemyList.txt");   // エネミーリストのファイルパス
    std::string line;                           // ファイルの1行

    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string loadName;       // 名前
        std::string loadAssetsName; // アセット
        std::string loadMaxHP;      // 最大HP
        std::string loadSpeed;      // 速度

        if (!std::getline(ss, loadName, ','))
        {
            continue;
        }
        
        if (!std::getline(ss, loadAssetsName, ','))
        {
            continue;
        }

        int maxHP = 0;
        if (std::getline(ss, loadMaxHP, ','))
        {
            maxHP = std::stoi(loadMaxHP);
        }

        float speed = 0;
        if (std::getline(ss, loadSpeed, ','))
        {
            speed = std::stof(loadSpeed);
        }

        m_EnemyTable.emplace(loadName, EnemyBreed(loadName, loadAssetsName, maxHP, speed));
    }
}