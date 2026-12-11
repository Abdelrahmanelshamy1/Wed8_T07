#pragma once
#pragma once

#include "Action.h"
#include <string>

using namespace std;

class SaveGridAction : public Action
{
    string filename;

public:
    SaveGridAction(ApplicationManager* pApp);

    virtual void ReadActionParameters();
    virtual void Execute();

    virtual ~SaveGridAction();
};