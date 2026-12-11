#pragma once
#pragma once

#include "Action.h"

class ShuffleCardAction : public Action
{
	// Note: this action has no parameters (no cell click is taken)

public:
	ShuffleCardAction(ApplicationManager* pApp); // A Constructor

	virtual void ReadActionParameters(); // This action has no parameters to read

	virtual void Execute(); // Moves the selected card to a random empty cell that is valid for it

	virtual ~ShuffleCardAction(); // A Virtual Destructor
};