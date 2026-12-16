#include "Card_MOV.h"
#include <fstream>

Card_MOV::Card_MOV(const CellPosition& pos) : NormalCard(pos) // set the cell position of the card
{
	cardCode = "MOV"; // set the inherited cardCode data member
	forward = true;
	//forward is a bool: true means forward, false means backward. It starts as forward.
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

	int choice = -1; //starts at -1 so the loop runs at least once
	while (choice != 0 && choice != 1) 
		//This loop keeps asking for input until the user enters 0 or 1.
	{
		pOutput->PrintMessage("New Card_MOV: Enter 1 for forward or 0 for backward ...");
		choice = pInput->GetInteger(pOutput);
		//1 true,0 false
		if (choice != 0 && choice != 1)
			pGrid->PrintErrorMessage("Error: enter 1 or 0. Click to continue ...");
	}

	forward = (choice == 1);
	pOutput->ClearStatusBar();
}

void Card_MOV::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Direction=" + (forward ? "Forward" : "Backward") + ">" + ". Click to continue ...");

	int dice = pPlayer->GetJustRolledDiceNum(); //This gets akher rakam zahar fel dice ll player. It will be used to move them forward or backward.

	if (forward)
	{
		// Move() moves the player and applies the destination card
		pPlayer->Move(pGrid, dice); // // normal move, applies a card there
	}
	else
	{
		int currentCellNum = pPlayer->GetCell()->GetCellPosition().GetCellNum();
		int target = currentCellNum - dice;
		if (target < 1)
			target = 1;
		//This calculates the cell number to move to, which is the current cell number minus the dice roll. If that goes below 1, it sets it to 1.
		pGrid->UpdatePlayerCell(pPlayer, CellPosition(target));
		// going backward: the destination card is NOT applied,move only, no card applied
	}
	//Forward calls Move, which moves the player and then checks for a card and applies it.
	//Backward calls UpdatePlayerCell, which only moves the player.
	//That also means backward skips the collision check that Move does. If you move back onto another player, they aren't killed.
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