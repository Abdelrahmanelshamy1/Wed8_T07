#pragma once
#pragma once

#include "Action.h"
#include <string>

using namespace std;

class OpenGridAction : public Action
{
    string filename;

public:
    OpenGridAction(ApplicationManager* pApp);

    virtual void ReadActionParameters();
    virtual void Execute();

    virtual ~OpenGridAction();
};