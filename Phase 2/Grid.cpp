#include "Grid.h"

#include "Cell.h"
#include "Card.h"
#include "Player.h"

Grid::Grid(Input * pInput, Output * pOutput) : pInput(pInput), pOutput(pOutput) // Initializing pInput, pOutput
{
	// Allocate the Cell Card of the cellList
	for (int i = NumVerticalCells-1; i >= 0 ; i--) // to allocate cells from bottom up
	{
		for (int j = 0; j < NumHorizontalCells; j++) // to allocate cells from left to right
		{
			cellList[i][j] = new Cell(i, j);
		}
	}

	// Allocate thePlayer Objects of the playerList
	for (int i = 0; i < MaxPlayerCount; i++) 
	{
		playerList[i] = new Player(cellList[NumVerticalCells-1][0], i); // first cell
		playerList[i]->Draw(pOutput); // initially draw players in the first cell
	}

	// Initialize currPlayerNumber with 0 (first player)
	currPlayerNumber = 0; // start with the first player

	// Initialize clipboard with NULL
	clipboard = NULL;
	selectCard = NULL;

	// Initialize endGame with false
	Winner = NULL;
	endGame = false;
}


// ========= Adding or Removing Cards to Cells =========


bool Grid::AddCardToCell(Card * pNewCard)  ///TODO: think if any validation is needed
{
	// Get the cell position of pNewCard
	CellPosition pos = pNewCard->GetPosition();

	if (pos.IsValidCell()) // Check if valid position
	{
		// Get the previous Card of the Cell
		Card * pPrevCard = cellList[pos.VCell()][pos.HCell()]->GetCard();
		if( pPrevCard)  // the cell already contains a card (if not null)
			return false; // do NOT add and return false

		// Set the card of the Cell with the new card
		cellList[pos.VCell()][pos.HCell()]->SetCard(pNewCard);
		return true; // indicating that addition is done
	}

	return false; // if not a valid position
}

void Grid::RemoveCardFromCell(const CellPosition & pos)
{
	if (pos.IsValidCell()) // Check if valid position
	{
		// Note: you can deallocate the object here before setting the pointer to null if it is needed

		cellList[pos.VCell()][pos.HCell()]->SetCard(NULL);
	}
}

void Grid::UpdatePlayerCell(Player * player, const CellPosition & newPosition)
{
	// Clear the player's circle from the old cell position
	player->ClearDrawing(pOutput);

	// Set the player's CELL with the new position
	Cell * newCell = cellList[newPosition.VCell()][newPosition.HCell()];
	player->SetCell(newCell);	

	// Draw the player's circle on the new cell position
	player->Draw(pOutput);
	
}


// ========= Setters and Getters Functions =========


Input * Grid::GetInput() const
{
	return pInput;
}

Output * Grid::GetOutput() const
{
	return pOutput;
}

void Grid::SetClipboard(Card * pCard) // to be used in copy/cut
{
	// you may update slightly in implementation if you want (but without breaking responsibilities)
	if (clipboard != NULL && clipboard != pCard)
		delete clipboard;
	clipboard = pCard;
}

Card * Grid::GetClipboard() const // to be used in paste
{
	return clipboard;
}

void Grid::SetSelectedCard(Card* pCard)
{
	if (selectCard != NULL)
	{
		CellPosition oldPos = selectCard->GetPosition();
		cellList[oldPos.VCell()][oldPos.HCell()]->SetHighlight(false);
	}
	selectCard = pCard;
	if (selectCard != NULL)
	{
		CellPosition newPos = selectCard->GetPosition();
		cellList[newPos.VCell()][newPos.HCell()]->SetHighlight(true);
	}
}

Card* Grid::GetSelectedCard() const
{
	return selectCard;
}

Card* Grid::GetCardAtCell(const CellPosition& pos)const
{
	if (!pos.IsValidCell())
	{
		return NULL;
	}
	return cellList[pos.VCell()][pos.HCell()]->GetCard();
}

void Grid::SetEndGame(bool endGame)
{
	this->endGame = endGame;
}

bool Grid::GetEndGame() const
{
	return endGame;
}

void Grid::AdvanceCurrentPlayer()
{
	int steps = 0;
	do {
		currPlayerNumber = (currPlayerNumber + 1) % MaxPlayerCount;
		steps++;
		if (!playerList[currPlayerNumber]->isDead()) {
			break;
		}
	} while (steps < MaxPlayerCount);
}

Player* Grid::GetOtherPlayerAtCell(const CellPosition& pos, Player* pAsker) const {
	for (int i = 0; i < MaxPlayerCount; i++) {
		if (playerList[i] == pAsker) {
			continue;
		}
		if (playerList[i]->GetCell()->GetCellPosition().GetCellNum() == pos.GetCellNum()) {
			return playerList[i];
		}
	}
	return NULL;
}

void Grid::SetCellHighlight(const CellPosition& pos, bool highlighted) {
	Cell* pCell = cellList[pos.VCell()][pos.HCell()];
	pCell->SetHighlight(highlighted);
	pCell->Draw(pOutput);
	for (int i = 0; i < MaxPlayerCount; i++) {
		if (playerList[i]->GetCell() == pCell) {
			playerList[i]->Draw(pOutput);
		}
	}
}


void Grid::ResetGame() {
	for (int i = 0; i < MaxPlayerCount; i++) {
		playerList[i]->Reset(this);
	}
	currPlayerNumber = 0;
	Winner = NULL;
	endGame = false;
}


// ========= Other Getters =========


Player * Grid::GetCurrentPlayer() const
{
	return playerList[currPlayerNumber];
}

Player* Grid::GetWinner() const {
	return Winner;
}

void Grid::SetWinner(Player* pWinner) {
	Winner = pWinner;
}

int Grid::CountKings() const
{
	int count = 0;
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			Card* pCard = cellList[i][j]->GetCard();
			if (pCard != NULL && pCard->GetCardCode() == "KNG")
				count++;
		}
	}
	return count;
}

// ========= User Interface Functions =========


void Grid::UpdateInterface() const
{
	if (UI.InterfaceMode == MODE_DESIGN)
	{
		// 1- Draw cells with or without cards 
		for (int i = NumVerticalCells-1; i >= 0 ; i--) // bottom up
		{
			for (int j = 0; j < NumHorizontalCells; j++) // left to right
			{
				cellList[i][j]->Draw(pOutput);
			}
		}

		// 2- Draw players
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			playerList[i]->Draw(pOutput);
		}
	}
	else // In PLAY Mode
	{
		// 1- Print Player's Info
		string playersInfo = "";
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			playerList[i]->AppendPlayerInfo(playersInfo); // passed by reference
			if (i < MaxPlayerCount-1) // except the last player
				playersInfo += ", ";
		}
		string colorNames[MaxPlayerCount] = { "Gold", "Blue", "White", "Red" };
		playersInfo += " | Turn: P" + to_string(currPlayerNumber) + " (" + colorNames[currPlayerNumber] + ")";

		pOutput->PrintPlayersInfo(playersInfo);

		// Note: UpdatePlayerCell() function --> already update drawing players in Play Mode
		//       so we do NOT need draw all players again in UpdateInterface() of the Play mode
		// In addition, cards do NOT change positions in Play Mode, so need to draw them here too
	}
}

void Grid::PrintErrorMessage(string msg)
{
	pOutput->PrintMessage(msg);
	int x, y;
	pInput->GetPointClicked(x, y);
	pOutput->ClearStatusBar();
}
Card* Grid::GetNextCard(const CellPosition& pos) const
{
	for (int i = pos.GetCellNum() + 1; i < NumHorizontalCells * NumVerticalCells; i++)
	{
		Card* pCard = GetCardAtCell(CellPosition::GetCellPositionFromNum(i));
		if (pCard != NULL)
			return pCard;
	}
	return NULL;
}

Card* Grid::GetPreviousCard(const CellPosition& pos) const
{
	for (int i = pos.GetCellNum() - 1; i >= 1; i--)
	{
		Card* pCard = GetCardAtCell(CellPosition::GetCellPositionFromNum(i));
		if (pCard != NULL)
			return pCard;
	}
	return NULL;
}
Player* Grid::GetPlayerAtCell(const CellPosition& pos) const
{
	if (!pos.IsValidCell())
		return NULL;

	for (int i = 0; i < MaxPlayerCount; i++)
	{
		if (!playerList[i]->isDead() &&
			playerList[i]->GetCell()->GetCellPosition().GetCellNum() == pos.GetCellNum())
			return playerList[i];
	}
	return NULL;
}

int Grid::GetPlayersAtCell(const CellPosition& pos, Player* found[]) const{
	if (!pos.IsValidCell()) return 0;
	int count = 0;
	for (int i = 0; i < MaxPlayerCount ; i++) {
		if (!playerList[i]->isDead() && playerList[i]->GetCell()->GetCellPosition().GetCellNum() == pos.GetCellNum()) {
			found[count] = playerList[i];
			count++;
		}
	}
	return count;
}

int Grid::CountCards() const
{
	int count = 0;
	for (int i = 0; i < NumVerticalCells; i++)
		for (int j = 0; j < NumHorizontalCells; j++)
			if (cellList[i][j]->GetCard() != NULL)
				count++;
	return count;
}

void Grid::SaveAll(ofstream& OutFile)
{
	for (int i = NumVerticalCells - 1; i >= 0; i--)
		for (int j = 0; j < NumHorizontalCells; j++)
			if (cellList[i][j]->GetCard() != NULL)
				cellList[i][j]->GetCard()->Save(OutFile);
}

Grid::~Grid()
{
	delete pInput;
	delete pOutput;
	delete clipboard;

	// Deallocate the Cell Card of the cellList
	for (int i = NumVerticalCells-1; i >= 0 ; i--) 
	{
		for (int j = 0; j < NumHorizontalCells; j++) 
		{
			delete cellList[i][j]->GetCard();
			delete cellList[i][j];
		}
	}

	// Deallocate the Player Objects of the playerList
	for (int i = 0; i < MaxPlayerCount; i++) 
	{
		delete playerList[i];
	}
	
}