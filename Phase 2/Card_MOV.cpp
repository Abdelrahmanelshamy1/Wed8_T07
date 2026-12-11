#include "Card_MOV.h"
#include <fstream>

Card_MOV::Card_MOV(const CellPosition& pos) : NormalCard(pos) // set the cell position of the card
{
	cardCode = "MOV"; // set the inherited cardCode data member
	forward = true;
}

Card* Card_MOV::CloneTo(const CellPosition& newPosition) const
{
	Card_MOV* copy = new Card_MOV(*this);
	copy->position = newPosition;
	return copy;
}

Card_MOV::~Card_MOV(void)
{
}

void Card_MOV::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	int choice = -1;
	while (choice != 0 && choice != 1)
	{
		pOutput->PrintMessage("New Card_MOV: Enter 1 for forward or 0 for backward ...");
		choice = pInput->GetInteger(pOutput);

		if (choice != 0 && choice != 1)
			pGrid->PrintErrorMessage("Error: enter 1 or 0. Click to continue ...");
	}

	forward = (choice == 1);
	pOutput->ClearStatusBar();
}

void Card_MOV::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Direction=" + (forward ? "Forward" : "Backward") + ">" + ". Click to continue ...");

	int dice = pPlayer->GetJustRolledDiceNum();

	if (forward)
	{
		// Move() moves the player and applies the destination card
		pPlayer->Move(pGrid, dice);
	}
	else
	{
		int currentCellNum = pPlayer->GetCell()->GetCellPosition().GetCellNum();
		int target = currentCellNum - dice;
		if (target < 1)
			target = 1;

		pGrid->UpdatePlayerCell(pPlayer, CellPosition(target));
		// going backward: the destination card is NOT applied
	}
}

void Card_MOV::SaveExtras(ofstream& OutFile)
{
	OutFile << " " << (forward ? 1 : 0);
}

void Card_MOV::Load(ifstream& Infile)
{
	Card::Load(Infile);
	int value;
	Infile >> value;
	forward = (value == 1);
}