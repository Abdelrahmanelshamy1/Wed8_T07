#include "NewGameAction.h"
#include "Grid.h"

NewGameAction::NewGameAction(ApplicationManager* pApp) : Action(pApp){

}

void NewGameAction::ReadActionParameters() {

}

void NewGameAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	pGrid->ResetGame();
	pGrid->GetOutput()->PrintMessage("New Game Started!");
}

NewGameAction::~NewGameAction() {

}