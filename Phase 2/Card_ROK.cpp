#include "Card_ROK.h"

#include "Grid.h"
#include "Player.h"
#include "Input.h"
#include "Output.h"

Card_ROK::Card_ROK(const CellPosition& pos) : ChessCard(pos)
{
	cardCode = "ROK";
}

Card_ROK::~Card_ROK()
{
}

bool Card_ROK::IsInRange(const CellPosition& pos) const
{
	if (!pos.IsValidCell())
		return false;

	CellPosition cardPos = GetPosition();

	// The card's own cell is not part of its range
	if (pos.VCell() == cardPos.VCell() && pos.HCell() == cardPos.HCell())
		return false;

	// A chess rook covers all cells in the same row and the same column
	return pos.VCell() == cardPos.VCell() || pos.HCell() == cardPos.HCell();
}

void Card_ROK::Apply(Grid* pGrid, Player* pPlayer)
{
	// TODO (Saturday): highlight the card range, wait for the click,
	// then send the chosen player back to cell 1 (without killing him)
}

Card* Card_ROK::CloneTo(const CellPosition& newPosition) const
{
	Card_ROK* copy = new Card_ROK(*this);
	copy->position = newPosition;
	return copy;
}