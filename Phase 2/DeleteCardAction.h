#pragma once
#include "Action.h"

class DeleteCardAction : public Action
{
public:
	DeleteCardAction(ApplicationManager* pApp);
	virtual void ReadActionParameters();
	virtual void Execute();
	virtual ~DeleteCardAction();
};