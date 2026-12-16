#include "Card_CRD.h"
#include <fstream>

Card_CRD::Card_CRD(const CellPosition& pos) : NormalCard(pos) // set the cell position of the card
{
	cardCode = "CRD"; // set the inherited cardCode data member
	goNext = true;
	//goNext is a bool: true means the next card, false means the previous one.
	// It starts as next.
}

Card* Card_CRD::CloneTo(const CellPosition& newPosition) const
{
	Card_CRD* copy = new Card_CRD(*this);
	copy->position = newPosition;
	return copy;
}

Card_CRD::~Card_CRD(void)
{
}

void Card_CRD::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	int choice = -1;
	while (choice != 0 && choice != 1)
	{
		pOutput->PrintMessage("New Card_CRD: Enter 1 for the next card or 0 for the previous card ...");
		choice = pInput->GetInteger(pOutput);

		if (choice != 0 && choice != 1)
			pGrid->PrintErrorMessage("Error: enter 1 or 0. Click to continue ...");
	}

	goNext = (choice == 1);
	pOutput->ClearStatusBar();
}

void Card_CRD::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Direction=" + (goNext ? "Next" : "Previous") + ">" + ". Click to continue ...");

	CellPosition currentPos = pPlayer->GetCell()->GetCellPosition();

	Card* pTarget;
	if (goNext)
		pTarget = pGrid->GetNextCard(currentPos);
	//asks the grid for the nearest card ahead or behind. 
	//pTarget points to that card.
	else
		pTarget = pGrid->GetPreviousCard(currentPos);

	// No card in that direction: nothing happens
	if (pTarget == NULL)
		return;

	pGrid->UpdatePlayerCell(pPlayer, pTarget->GetPosition());

	// Going next: the reached card is applied.
	// Going previous: it is NOT applied (avoids infinite loops).
	if (goNext)
		pTarget->Apply(pGrid, pPlayer);
}

void Card_CRD::SaveExtras(ofstream& OutFile)
{
	OutFile << " " << (goNext ? 1 : 0);
}

void Card_CRD::Load(ifstream& Infile)
{
	Card::Load(Infile);
	int value;
	Infile >> value;
	goNext = (value == 1);
}