#include "RollDiceAction.h"

#include "Grid.h"
#include "Player.h"

#include <time.h> 

RollDiceAction::RollDiceAction(ApplicationManager *pApp) : Action(pApp)
{
}

void RollDiceAction::ReadActionParameters()
{
	
}

void RollDiceAction::Execute()
{
		
	Grid* pGrid = pManager->GetGrid();
	if (pGrid->GetEndGame()) {
		pGrid->GetOutput()->PrintMessage("Game over! Player " + to_string(pGrid->GetWinner()->GetPlayerNum()) + " won. Click New Game to play again.");
		return;
	}
	Player* currentPlayer = pGrid->GetCurrentPlayer();

	if (currentPlayer->ConsumeSkipNextRoll())
	{
		pGrid->GetOutput()->PrintMessage("P" + to_string(currentPlayer->GetPlayerNum()) + "'s roll is skipped (DIC card).");
		pGrid->AdvanceCurrentPlayer();
		return;
	}

	do {
		int diceNumber = 1 + rand() % 6;

		pGrid->GetOutput()->PrintMessage("P" + to_string(currentPlayer->GetPlayerNum()) + " rolled " + to_string(diceNumber) + ".");
		currentPlayer->Move(pGrid, diceNumber);

		if (pGrid->GetEndGame())
			break;
	}
	while (currentPlayer->ConsumeExtraRoll());
	if (!pGrid->GetEndGame())
	pGrid->AdvanceCurrentPlayer();
	
}

RollDiceAction::~RollDiceAction()
{
}
