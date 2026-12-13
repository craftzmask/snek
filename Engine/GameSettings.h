#pragma once
#include <string>
#include <fstream>

class GameSettings
{
public:
	GameSettings(const std::string& filename)
	{
		std::ifstream in(filename);
		for (std::string line; std::getline(in, line);)
		{
			if (line == "[Tile Size]")
			{
				in >> tileSize;
			}
			else if (line == "[Board Size]")
			{
				in >> boardWidth >> boardHeight;
			}
			else if (line == "[Speedup Factor]")
			{
				in >> speedupFactor;
			}
			else if (line == "[Poison Amount]")
			{
				in >> poisonAmount;
			}
			else if (line == "[Goal Amount]")
			{
				in >> goalAmount;
			}
		}
	}

	int GetTileSize() const
	{
		return tileSize;
	}

	int GetBoardWidth() const
	{
		return boardWidth;
	}

	int GetBoardHeight() const
	{
		return boardHeight;
	}

	int GetPoisonAmount() const
	{
		return poisonAmount;
	}

	int GetGoalAmount() const
	{
		return goalAmount;
	}

	float GetSpeedupFactor() const
	{
		return speedupFactor;
	}

private:
	int tileSize;
	int boardWidth;
	int boardHeight;
	int poisonAmount;
	int goalAmount;
	float speedupFactor;
};