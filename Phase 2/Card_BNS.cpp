#include "Card_BNS.h"
#include <fstream>

Card_BNS::Card_BNS(const CellPosition& pos)
	: NormalCard(pos)
{
	cardCode = "BNS";
	action = "health";
	amount = 0;
}

Card* Card_BNS::CloneTo(const CellPosition& newPosition) const
{
	Card_BNS* copy = new Card_BNS(*this);
	copy->position = newPosition;
	return copy;
}

Card_BNS::~Card_BNS(void)
{
}

void Card_BNS::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_BNS: Enter action (lives/health) ...");
	action = pInput->GetSrting(pOutput);

	pOutput->PrintMessage("New Card_BNS: Enter amount ...");
	amount = pInput->GetInteger(pOutput);

	pOutput->ClearStatusBar();
}

void Card_BNS::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Action=" + action + ", Amount=" + to_string(amount) + ">" + ". Click to continue ...");

	if (action == "lives")
	{
		int newLives = pPlayer->GetLives() + amount;

		if (newLives > 3)
			newLives = 3;

		pPlayer->SetLives(newLives);
	}
	else
	{
		int newHealth = pPlayer->GetHealth() + amount;

		if (newHealth > 100)
			newHealth = 100;

		pPlayer->SetHealth(newHealth);
	}
}

void Card_BNS::SaveExtras(ofstream& OutFile)
{
	OutFile << " " << action << " " << amount;
}

void Card_BNS::Load(ifstream& Infile)
{
	Card::Load(Infile);

	Infile >> action;
	Infile >> amount;
}