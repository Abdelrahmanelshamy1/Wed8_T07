#include "Input.h"

#include "Output.h"

//======================================================================================//
//								General Functions									    //
//======================================================================================//

Input::Input(window* pW)
{
	pWind = pW; // point to the passed window
}

////////////////////////////////////////////////////////////////////////////////////////// 

void Input::GetPointClicked(int& x, int& y) const
{
	pWind->WaitMouseClick(x, y); // Note: x and y of WaitMouseClick are sent by reference
}

////////////////////////////////////////////////////////////////////////////////////////// 

string Input::GetString(Output* pO) const
{
	string Label;
	char Key;
	while (1)
	{
		pWind->WaitKeyPress(Key);
		if (Key == 27)	// ESCAPE key is pressed
			return "";	// returns nothing as user has cancelled label
		if (Key == 13)	// ENTER key is pressed
			return Label;
		if ((Key == 8) && (Label.size() >= 1))	// BackSpace is pressed
			Label.resize(Label.size() - 1);
		else
			Label += Key;
		if (pO)
			pO->PrintMessage(Label);
	}
}

////////////////////////////////////////////////////////////////////////////////////////// 

int Input::GetInteger(Output* pO) const
{

	///TODO: implement the GetInteger function as described in Input.h file 
	//       using function GetString() defined above and function stoi()
	while (true) {
		string s = GetString(pO);

		bool valid = (s.size() > 0 && s.size() <= 9);
		for (int i = 0; i < (int)s.size(); i++) {
			if (i == 0 && s[i] == '-' && s.size() > 1) {
				continue;
			}
			if (s[i] < '0' || s[i] > '9') {
				valid = false;
			}
		}
		if (valid) {
			return stoi(s);
		}
		if (pO) {
			pO->PrintMessage("Invalid number, please enter an integer:");
		}
	}

	// Note: stoi(s) converts string s into its equivalent integer (for example, "55" is converted to 55)
	 // this line should be changed with your implementation
}

//======================================================================================//
//								Game  Functions									        //
//======================================================================================//

ActionType Input::GetUserAction() const
{
	int x = -1, y = -1;
	GetPointClicked(x, y);

	//  ============ GUI in the Design mode ============
	if (UI.InterfaceMode == MODE_DESIGN)
	{
		// [1] If user clicks on the Toolbar
		if (y >= 0 && y < UI.ToolBarHeight)
		{
			// Check which Menu item was clicked
			// ==> This assumes that menu items are lined up horizontally <==

			int ClickedItemOrder = (x / UI.MenuItemWidth);

			// Divide x coord of the point clicked by the menu item width (integer division)
			// If division result is 0 ==> first item is clicked, if 1 ==> 2nd item and so on

			switch (ClickedItemOrder)
			{
			case ITM_ADD_CARD: return ADD_CARD;
			case ITM_SELECT_CARD: return SELECT_CARD;
			case ITM_COPY_CARD: return COPY_CARD;
			case ITM_PASTE_CARD: return PASTE_CARD;
			case ITM_DELETE_CARD: return DELETE_CARD;
			case ITM_MOVE_CARD: return MOVE_CARD;
			case ITM_SHUFFLE_CARD: return SHUFFLE_CARD;
			case ITM_SAVE_GRID: return SAVE_GRID;
			case ITM_OPEN_GRID: return OPEN_GRID;
			case ITM_EXIT: return EXIT;
			case ITM_SWITCH_TO_PLAY_MODE: return TO_PLAY_MODE;

				//  case DESIGN_ITM_COUNT: return ; 
		    ///TODO: Add cases for the other items of Design Mode




			default: return EMPTY;	// A click on empty place in toolbar
			}
		}

		// [2] User clicks on the grid area
		if ((y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;
		}

		// [3] User clicks on the status bar
		return STATUS;
	}

	// ============ GUI in the Play mode ============
	else
	{
		///TODO:
		// perform checks similar to Design mode checks above for the Play Mode
		// and return the corresponding ActionType
		if (UI.InterfaceMode == MODE_PLAY)
		{
			if (y >= 0 && y < UI.ToolBarHeight)
			{
				int ClickedItemOrder = (x / UI.MenuItemWidth);

				switch (ClickedItemOrder)
				{
				case ITM_ROLL_DICE: return ROLL_DICE;
				case ITM_INPUT_DICE_VALUE: return INPUT_DICE_VALUE;
				case ITM_NEW_GAME: return NEW_GAME;
				case ITM_SWITCH_TO_DESIGN_MODE: return TO_DESIGN_MODE;
				case ITM_EXIT_PLAY: return EXIT;
				default: return EMPTY;

				}
			}
		}

		// [2] User clicks on the grid area
		if ((y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;
		}

		// [3] User clicks on the status bar
		return STATUS;




	}

}

////////////////////////////////////////////////////////////////////////////////////////// 

CellPosition Input::GetCellClicked() const
{
	int x, y;
	pWind->WaitMouseClick(x, y);	// Get the coordinates of the user click
	CellPosition cellPos;	// Create a CellPosition object to be returned
	

	if (x >= 0 && x < UI.width &&
		y >= UI.ToolBarHeight && y < UI.height - UI.StatusBarHeight &&
		UI.CellWidth > 0 && UI.CellHeight > 0)
	{
		cellPos.SetHCell(x / UI.CellWidth);
		cellPos.SetVCell((y - UI.ToolBarHeight) / UI.CellHeight);
	}
	return cellPos;
}

////////////////////////////////////////////////////////////////////////////////////////// 