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
	if (pos.GetVCell() == cardPos.GetVCell() && pos.GetHCell() == cardPos.GetHCell())
		return false;

	// A chess rook covers all cells in the same row and the same column
	return pos.GetVCell() == cardPos.GetVCell() || pos.GetHCell() == cardPos.GetHCell();
}

void Card_ROK::Apply(Grid* pGrid, Player* pPlayer)
{
	Output* pOutput = pGrid->GetOutput();
	Input* pInput = pGrid->GetInput();

	pGrid->PrintErrorMessage("You have reached a ROK card. Click to continue ...");

	// Highlight all the cells of the rook range
	HighlightRange(pGrid, true);

	// Check whether at least one player is standing in the rook range
	bool playerExistsInRange = false;
	for (int cellNum = 1; cellNum <= NumVerticalCells * NumHorizontalCells; cellNum++)
	{
		CellPosition testPos(cellNum);
		if (IsInRange(testPos) && pGrid->GetPlayerAtCell(testPos) != NULL)
		{
			playerExistsInRange = true;
			break;
		}
	}

	// If nobody is in the range, there is nothing to do
	if (!playerExistsInRange)
	{
		pGrid->PrintErrorMessage("No player is in the rook range. Click to continue ...");
		HighlightRange(pGrid, false);
		pOutput->ClearStatusBar();
		return;
	}

	// The stepping player clicks the cell of the player he wants to send back to cell 1
	Player* chosenPlayer = NULL;
	while (chosenPlayer == NULL)
	{
		pOutput->PrintMessage("ROK: Click a highlighted cell that has a player.");
		CellPosition clickedPos = pInput->GetCellClicked();

		if (!IsInRange(clickedPos))
			continue; // a click outside the range does nothing

		chosenPlayer = pGrid->GetPlayerAtCell(clickedPos); // an empty cell gives NULL, so we ask again
	}

	// Send the chosen player back to cell 1 WITHOUT killing him
	// (his lives and health stay the same)
	pGrid->UpdatePlayerCell(chosenPlayer, CellPosition(1));

	// Remove the highlight of the range
	HighlightRange(pGrid, false);
	pOutput->ClearStatusBar();
}

Card* Card_ROK::CloneTo(const CellPosition& newPosition) const
{
	Card_ROK* copy = new Card_ROK(*this);
	copy->position = newPosition;
	return copy;
}