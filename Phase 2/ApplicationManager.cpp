#include "ApplicationManager.h"

#include "Grid.h"
#include "AddCardAction.h"
#include "RollDiceAction.h"
#include "SelectCardAction.h"
#include "InputDiceAction.h"
#include "NewGameAction.h"

///TODO: Add #include for all action types

ApplicationManager::ApplicationManager()
{
	// Create Input, output and Grid
	pOutput = new Output();
	pInput = pOutput->CreateInput();
	pGrid = new Grid(pInput, pOutput);
}

////////////////////////////////////////////////////////////////////////////////////

ApplicationManager::~ApplicationManager()
{
	delete pGrid;
}

//==================================================================================//
//								Interface Management Functions						//
//==================================================================================//

Grid * ApplicationManager::GetGrid() const
{
	return pGrid;
}

void ApplicationManager::UpdateInterface() const
{
	pGrid->UpdateInterface();
}

//==================================================================================//
//								Actions Related Functions							//
//==================================================================================//

ActionType ApplicationManager::GetUserAction() const
{
	// Ask the input to get the action from the user.
	return pInput->GetUserAction();
}

////////////////////////////////////////////////////////////////////////////////////

// Creates an action and executes it
void ApplicationManager::ExecuteAction(ActionType ActType) 
{
	Action* pAct = NULL;

	// According to Action Type, create the corresponding action object
	switch (ActType)
	{

	case ADD_CARD:
		// create an object of AddCardAction here
		pAct = new AddCardAction(this);
		break;

	case EXIT:
		break;

	case TO_PLAY_MODE:
		pOutput->CreatePlayModeToolBar(); // temporary till you made its action class (CHANGE THIS LATTER)
		break;

	case ROLL_DICE:
		// create an object of RollDiceAction here
		pAct = new RollDiceAction(this);
		break;

	case TO_DESIGN_MODE:
		pOutput->CreateDesignModeToolBar(); // temporary till you made its action class (CHANGE THIS LATTER)
		break;
	
	//----------DESIGN MODE(OMAR)-----------------
	case SELECT_CARD:
		pAct = new SelectCardAction(this);
		break;
	case COPY_CARD:
		pOutput->PrintMessage("COPY_CARD: not implemented yet");
		// pAct = new CopyCardAction(this);
		break;
	case PASTE_CARD:
		pOutput->PrintMessage("PASTE_CARD: not implemented yet");
		// pAct = new PasteCardAction(this);
		break;
	case DELETE_CARD:
		pOutput->PrintMessage("DELETE_CARD: not implemented yet");
		// pAct = new DeleteCardAction(this);
		break;
	case MOVE_CARD:
		pOutput->PrintMessage("MOVE_CARD: not implemented yet");
		// pAct = new MoveCardAction(this);
		break;
	case SHUFFLE_CARD:
		pOutput->PrintMessage("SHUFFLE_CARD: not implemented yet");
		// pAct = new ShuffleCardAction(this);
		break;
	case SAVE_GRID:
		pOutput->PrintMessage("SAVE_GRID: not implemented yet");
		// pAct = new SaveGridAction(this);
		break;
	case OPEN_GRID:
		pOutput->PrintMessage("OPEN_GRID: not implemented yet");
		// pAct = new OpenGridAction(this);
		break;

		//------PLAY MODE(ABDO)---------
	case INPUT_DICE_VALUE:
		pAct = new InputDiceAction(this);
		break;

	case NEW_GAME:
		pAct = new NewGameAction(this);
		break;


	case STATUS:	// a click on the status bar ==> no action
		return;
	}

	// Execute the created action
	if(pAct != NULL)
	{
		pAct->Execute(); // Execute
		delete pAct;	 // Action is not needed any more after executing ==> delete it
		pAct = NULL;
	}
}
