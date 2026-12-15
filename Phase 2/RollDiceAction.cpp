#include "RollDiceAction.h"

#include "Grid.h"
#include "Player.h"

#include <time.h> // used to in srand to generate random numbers with different seed

RollDiceAction::RollDiceAction(ApplicationManager *pApp) : Action(pApp)
{
}

void RollDiceAction::ReadActionParameters()
{
	// no parameters to read from user
}

void RollDiceAction::Execute()
{
		
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- Check if the Game is ended (Use the GetEndGame() function of pGrid), if yes, make the appropriate action
	Grid* pGrid = pManager->GetGrid();
	if (pGrid->GetEndGame()) {
		pGrid->GetOutput()->PrintMessage("Game over! Player " + to_string(pGrid->GetWinner()->GetPlayerNum()) + " won. Click New Game to play again.");
		return;
	}
	// -- If not ended, do the following --:
	Player* currentPlayer = pGrid->GetCurrentPlayer();

	// A skip flag is consumed only when this player's next turn arrives.
	if (currentPlayer->ConsumeSkipNextRoll())
	{
		pGrid->GetOutput()->PrintMessage("P" + to_string(currentPlayer->GetPlayerNum()) + "'s roll is skipped (DIC card).");
		pGrid->AdvanceCurrentPlayer();
		return;
	}
	// 2- Generate a random number from 1 to 6 --> This step is done for you
	do {
		int diceNumber = 1 + rand() % 6;// from 1 to 6 --> should change seed

		pGrid->GetOutput()->PrintMessage("P" + to_string(currentPlayer->GetPlayerNum()) + " rolled " + to_string(diceNumber) + ".");
		// 3- Get the "current" player from pGrid
		currentPlayer->Move(pGrid, diceNumber);

		if (pGrid->GetEndGame())
			break;
	}
	// 4- Move the currentPlayer using function Move of class player
	while (currentPlayer->ConsumeExtraRoll());
	// 5- Advance the current player number of pGrid
	if (!pGrid->GetEndGame())
	pGrid->AdvanceCurrentPlayer();
	

	// NOTE: the above guidelines are the main ones but not a complete set (You may need to add more steps).

}

RollDiceAction::~RollDiceAction()
{
}
