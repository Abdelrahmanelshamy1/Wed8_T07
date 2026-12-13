#include "SwitchToPlayModeAction.h"
#include "Grid.h"


SwitchToPlayModeAction::SwitchToPlayModeAction(ApplicationManager* pApp) : Action(pApp){

}

void SwitchToPlayModeAction::ReadActionParameters() {

}

void SwitchToPlayModeAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	pGrid->SetSelectedCard(NULL);
	pGrid->UpdateInterface();
	pGrid->GetOutput()->CreatePlayModeToolBar();
	pGrid->ResetGame();
	pGrid->GetOutput()->PrintMessage("Play Mode. P0's Turn, Roll The Dice!");
}

SwitchToPlayModeAction::~SwitchToPlayModeAction() {

}