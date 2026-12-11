#include "Card_DIC.h"
#include <fstream>

Card_DIC::Card_DIC(const CellPosition& pos)
	: NormalCard(pos)
{
	cardCode = "DIC";
	action = "extra";
}

Card* Card_DIC::CloneTo(const CellPosition& newPosition) const
{
	Card_DIC* copy = new Card_DIC(*this);
	copy->position = newPosition;
	return copy;
}

Card_DIC::~Card_DIC(void)
{
}

void Card_DIC::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_DIC: Enter action (extra/skip) ...");

	action = pInput->GetString(pOutput);

	pOutput->ClearStatusBar();
}

void Card_DIC::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Action=" + action + ">. Click to continue ...");

	if (action == "extra")
		pPlayer->SetExtraRoll(true);
	else
		pPlayer->SetSkipNextRoll(true);
}

void Card_DIC::SaveExtras(ofstream& OutFile)
{
	OutFile << " " << action;
}

void Card_DIC::Load(ifstream& Infile)
{
	Card::Load(Infile);

	Infile >> action;
}