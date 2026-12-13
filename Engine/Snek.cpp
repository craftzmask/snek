#include "Snek.h"

Snek::Snek(const Location& loc)
{
	segments.emplace_back(loc);
}

void Snek::Draw(Board& brd) const
{
	for (const auto& segment : segments)
	{
		segment.Draw(brd);
	}
}

void Snek::MoveBy(const Location& deltaLoc)
{
	for (int i = segments.size() - 1; i > 0; --i)
	{
		segments[i].Follow(segments[i - 1]);
	}

	segments[0].MoveBy(deltaLoc);
}

void Snek::GrowUp()
{
	if (segments.size() < nSegnmentMax)
	{
		segments.emplace_back(bodyColors[segments.size() % nBodyColors]);
	}
}

Location Snek::GetNextHeadLocation(const Location& deltaLoc) const
{
	Location loc(segments[0].GetLocation());
	loc.Add(deltaLoc);
	return loc;
}

bool Snek::IsInTile(const Location& loc) const
{
	for (const auto& segment : segments)
	{
		const Location segmentLoc = segment.GetLocation();
		if (segmentLoc.x == loc.x && segmentLoc.y == loc.y) {
			return true;
		}
	}
	return false;
}

// Prevent the next head touch the tail because next head
// may touch the tail which has not been moved up yet
// causing the wrong detection
bool Snek::IsInTileExceptTail(const Location& loc) const
{
	for (int i = 0; i < segments.size() - 1; ++i) {
		const Location segmentLoc = segments[i].GetLocation();
		if (segmentLoc.x == loc.x && segmentLoc.y == loc.y) {
			return true;
		}
	}
	return false;
}

Snek::Segment::Segment(const Location& loc)
	:
	loc(loc),
	c(Snek::headColor)
{}

Snek::Segment::Segment(const Color& bodyColor)
	:
	c(bodyColor)
{}

void Snek::Segment::MoveBy(const Location& loc)
{
	this->loc.Add(loc);
}

void Snek::Segment::Follow(const Segment& next)
{
	loc = next.loc;
}

void Snek::Segment::Draw(Board& brd) const
{
	brd.DrawCell(loc, c);
}

const Location& Snek::Segment::GetLocation() const
{
	return loc;
}
