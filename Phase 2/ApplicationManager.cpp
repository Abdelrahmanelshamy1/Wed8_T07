#include "ApplicationManager.h"

#include "Grid.h"
#include "AddCardAction.h"
#include "RollDiceAction.h"
#include "SelectCardAction.h"
#include "DeleteCardAction.h"
#include "MoveCardAction.h"
#include "ShuffleCardAction.h"
#include "CopyCardAction.h"
#include "PasteCardAction.h"
#include "InputDiceAction.h"
#include "SaveGridAction.h"
#include "OpenGridAction.h"
#include "NewGameAction.h"
#include "SwitchToPlayModeAction.h"
#include "SwitchToDesignModeAction.h"
#include <cstdlib>
#include <ctime>



ApplicationManager::ApplicationManager()
{
	pOutput = new Output();
	pInput = pOutput->CreateInput();
	pGrid = new Grid(pInput, pOutput);
	srand((unsigned int)time(NULL));
}


ApplicationManager::~ApplicationManager()
{
	delete pGrid;
}


Grid * ApplicationManager::GetGrid() const
{
	return pGrid;
}

void ApplicationManager::UpdateInterface() const
{
	pGrid->UpdateInterface();
}


ActionType ApplicationManager::GetUserAction() const
{
	return pInput->GetUserAction();
}


void ApplicationManager::ExecuteAction(ActionType ActType) 
{
	pOutput->ClearStatusBar();
	Action* pAct = NULL;

	switch (ActType)
	{

	case ADD_CARD:
		pAct = new AddCardAction(this);
		break;

	case EXIT:
		break;

	case TO_PLAY_MODE:
		pAct = new SwitchToPlayModeAction(this); 
		break;

	case ROLL_DICE:
		pAct = new RollDiceAction(this);
		break;

	case TO_DESIGN_MODE:
		pAct = new SwitchToDesignModeAction(this);
		break;
	
	case SELECT_CARD:
		pAct = new SelectCardAction(this);
		break;
	case COPY_CARD:
		pAct = new CopyCardAction(this);
		break;
	case PASTE_CARD:
		pAct = new PasteCardAction(this);
		break;
	case DELETE_CARD:
		pAct = new DeleteCardAction(this);
		break;
	case MOVE_CARD:
		pAct = new MoveCardAction(this);
		break;
	case SHUFFLE_CARD:
		pAct = new ShuffleCardAction(this);
		break;
	case SAVE_GRID:
		pAct = new SaveGridAction(this);
		break;
	case OPEN_GRID:
		pAct = new OpenGridAction(this);
		break;
	case INPUT_DICE_VALUE:
		pAct = new InputDiceAction(this);
		break;

	case NEW_GAME:
		pAct = new NewGameAction(this);
		break;


	case STATUS:
		return;
	}

	if(pAct != NULL)
	{
		pAct->Execute(); 
		delete pAct;
		pAct = NULL;
	}
}