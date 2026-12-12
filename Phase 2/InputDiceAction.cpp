#include "InputDiceAction.h"

#include "Grid.h"
#include "Player.h"

InputDiceAction::InputDiceAction(ApplicationManager* pApp) : Action(pApp) {
	diceValue = 0;
}

void InputDiceAction::ReadActionParameters() {
	Grid* pGrid = pManager->GetGrid();
	pGrid->GetOutput()->PrintMessage("Enter Dice Value (1-6): ");
	while (true) {
		diceValue = pGrid->GetInput()->GetInteger(pGrid->GetOutput());
		bool valid = (diceValue > 0 && diceValue <= 6);
		
		if (valid) {
			return;
		}
		pGrid->GetOutput()->PrintMessage("Dice value must be 1 to 6. Enter again:");
	}
}

void InputDiceAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	if (pGrid->GetEndGame()) {
		pGrid->GetOutput()->PrintMessage("Good Game! Click New Game To Play Again.");
		return;
	}
	Player* currPlayer = pGrid->GetCurrentPlayer();
	if (currPlayer->ConsumeSkipNextRoll()) {
		pGrid->GetOutput()->PrintMessage("Your next roll is skipped.");
		pGrid->AdvanceCurrentPlayer();
		return;
	}
	do {
		ReadActionParameters();
		currPlayer->Move(pGrid, diceValue);
		if (pGrid->GetEndGame()) {
			pGrid->GetOutput()->PrintMessage("Good Game! Click New Game To Play Again.");
			break;
		}
	} while (currPlayer->ConsumeExtraRoll());
	if (!pGrid->GetEndGame()) {
		pGrid->AdvanceCurrentPlayer();
	}
}

InputDiceAction::~InputDiceAction() {

}