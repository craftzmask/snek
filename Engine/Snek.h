#pragma once

#include "Location.h"
#include "Board.h"
#include <vector>

class Snek
{
private:
	class Segment
	{
	public:
		Segment(const Location& loc);
		Segment(const Color& bodyColor);
		void MoveBy(const Location& loc);
		void Follow(const Segment& next);
		void Draw(Board& brd) const;
		const Location& GetLocation() const;
	private:
		Location loc;
		Color c;
	};

public:
	Snek(const Location& loc);
	void Draw(Board& brd) const;
	void MoveBy(const Location& deltaLoc);
	void GrowUp();
	bool IsInTile(const Location& loc) const;
	bool IsInTileExceptTail(const Location& loc) const;
	Location GetNextHeadLocation(const Location& deltaLoc) const;

private:
	static constexpr Color headColor = Colors::Yellow;
	static constexpr int nSegnmentMax = 100;
	std::vector<Segment> segments;
	static constexpr int nBodyColors = 4;
	static constexpr Color bodyColors[] = {
		{ 10, 100, 32 },
		{ 10, 130, 48 },
		{ 18, 160, 48 },
		{ 10, 130, 48 },
	};
};