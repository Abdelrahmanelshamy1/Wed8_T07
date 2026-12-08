#pragma once

#include "Action.h"

class SelectCardAction : public Action
{
	// [Action Parameter]
	CellPosition cardPosition; // the cell position clicked by the user (invalid if the user cancelled)

public:
	SelectCardAction(ApplicationManager* pApp); // A Constructor

	virtual void ReadActionParameters(); // Asks the user to click on a card cell (repeats until a card cell is clicked)

	virtual void Execute(); // Makes the clicked card the only selected card (highlighted)

	virtual ~SelectCardAction(); // A Virtual Destructor
};