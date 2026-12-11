#include "SwitchToDesignModeAction.h"
#include "Grid.h"


SwitchToDesignModeAction::SwitchToDesignModeAction(ApplicationManager* pApp) : Action(pApp) {

}

void SwitchToDesignModeAction::ReadActionParameters() {

}

void SwitchToDesignModeAction::Execute() {
	Grid* pGrid = pManager->GetGrid();
	pGrid->GetOutput()->CreateDesignModeToolBar();
	pGrid->ResetGame();
	pGrid->GetOutput()->PrintMessage("Design Mode. Edit The Grid!");
}

SwitchToDesignModeAction::~SwitchToDesignModeAction() {

}