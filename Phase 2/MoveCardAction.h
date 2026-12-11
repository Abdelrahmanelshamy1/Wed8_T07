#pragma once
#pragma once

#include "Action.h"

class MoveCardAction : public Action
{
	CellPosition destination; 

public:
	MoveCardAction(ApplicationManager* pApp); 

	virtual void ReadActionParameters();

	virtual void Execute(); 

	virtual ~MoveCardAction();
};