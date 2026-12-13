#include "Player.h"

#include "NormalCard.h"
#include "ChessCard.h"

Player::Player(Cell * pCell, int playerNum) : playerNum(playerNum), lives(3), health(100), justRolledDiceNum(0), extraRoll(false), skipNextRoll(false)
{
	this->pCell = pCell;

	// Make all the needed initialization or validations
}

// ====== Setters and Getters ======

void Player::SetCell(Cell * cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

void Player::SetLives(int lives)
{
	if (lives < 0) lives = 0;
	if (lives > 3) lives = 3;
	this->lives = lives;
}

int Player::GetLives() const
{
	return lives;
}

int Player::GetPlayerNum() const { 
	return playerNum; 
}

void Player::SetHealth(int health)
{
	if (health < 0) health = 0;
	if (health > 100) health = 100;
	this->health = health;
}

int Player::GetHealth() const
{
	return health;

}
void Player::SetExtraRoll(bool value)
{
	extraRoll = value;
}
bool Player::HasExtraRoll() const
{
	return extraRoll;
}

bool Player::ConsumeExtraRoll()
{
	bool hadExtraRoll = extraRoll;
	extraRoll = false;
	return hadExtraRoll;
}

void Player::SetSkipNextRoll(bool value)
{
	skipNextRoll = value;
}

bool Player::ConsumeSkipNextRoll()
{
	bool mustSkip = skipNextRoll;
	skipNextRoll = false;
	return mustSkip;
}

int Player::GetJustRolledDiceNum() const
{
	return justRolledDiceNum;
}
// ====== Drawing Functions ======

void Player::Draw(Output* pOutput) const
{
	color playerColor = UI.PlayerColors[playerNum];


	///TODO: use the appropriate output function to draw the player with "playerColor"
	CellPosition position = pCell->GetCellPosition();
	pOutput->DrawPlayer(position, playerNum, playerColor);
}

void Player::ClearDrawing(Output* pOutput) const
{
	// To remove the player from cell, draw the player circle with the cell background color

	color cellColor;


	///TODO: Use UI.CellColor_NoCard, UI.CellColor_HasNormCard, UI.CellColor_HasChessCard 
	//       appropriately to set the cellColor variable. 
	//       You will use pCell->GetCard() of class Cell and GetCellColor() of class Card
	//       (Note: NO need for the dynamic_cast here to know the color, 
	//              the virtual GetCellColor() performs the operation)
	CellPosition position = pCell->GetCellPosition();
	if (pCell->GetCard() == NULL) {
		cellColor = UI.CellColor_NoCard;
	}
	else {
		cellColor = pCell->GetCard()->GetCellColor();
	}
	///TODO: use the appropriate output function to draw the player with "cellColor" (to clear it)
	pOutput->DrawPlayer(position, playerNum, cellColor);

}

// ====== Game Functions ======

void Player::Move(Grid * pGrid, int diceNumber)
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==
	
	// 1- Set the justRolledDiceNum with the passed diceNumber, this data is used in some cards
	justRolledDiceNum = diceNumber;
	// 2- Get the player current cell position, say "position", and add to it the diceNumber to update it with the new position
	//    Using the appropriate function of CellPosition class
	CellPosition position = pCell->GetCellPosition();
	int newCellNum = position.GetCellNum() + justRolledDiceNum;
	if (newCellNum > 100) {
		pGrid->GetOutput()->PrintMessage("Roll too high to reach cell 100. Turn skipped.");
		return;
	}
	else if (newCellNum == 100) {
		ClearDrawing(pGrid->GetOutput());
		pGrid->SetWinner(this);
		pGrid->GetOutput()->PrintMessage("Game over! Player " + to_string(playerNum) + " won. Click New Game to play again.");
		pGrid->SetEndGame(true);
	}
	else {
		position.AddCellNum(diceNumber);
		pGrid->UpdatePlayerCell(this, position);
		CheckCollision(pGrid);
		Card* pCard = pCell->GetCard();
		if (pCard != NULL) {
			pCard->Apply(pGrid, this);
			CheckCollision(pGrid);
		}
	}
	
	
	// 3- Use pGrid->UpdatePlayerCell() func to Update player's cell POINTER (pCell) with the cell in the passed "position" (the updated one)
	//    the importance of this function is that it Updates the pCell pointer of the player and Draws it in the new position
	// 4- If the destination cell of the move contains another existing player, kill the existing player (Collision Rule)

	// 5- Apply() the card of the reached destination cell (if any)

	// 6- Check if the player reached the end cell of the whole game, and if yes, Set end game with true: pGrid->SetEndGame(true)


	// NOTE: the above guidelines are the main ones but not a complete set (You may need to add more steps).

}

void Player::Kill(Grid* pGrid) {
	if (isDead()) {
		return;
	}
	lives--;
	if (lives == 0) {
		health = 0;
	}
	else {
		health = 100;
	}
	
	CellPosition pos(1);
	pGrid->UpdatePlayerCell(this, pos);
}

bool Player::isDead() const {
	return lives == 0;
}

void Player::Reset(Grid* pGrid) {
	lives = 3;
	health = 100;
	CellPosition pos(1);
	pGrid->UpdatePlayerCell(this, pos);
	this->justRolledDiceNum = 0;
	extraRoll = false;
	skipNextRoll = false;
}


void Player::AppendPlayerInfo(string & playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(" ;
	playersInfo += to_string(health) + ", ";
	playersInfo += to_string(lives) + ")";
}

void Player::CheckCollision(Grid* pGrid)
{
	if (pGrid->GetEndGame())
		return;
	CellPosition myPos = pCell->GetCellPosition();
	if (myPos.GetCellNum() == 1)
		return;
	Player* pOther = pGrid->GetOtherPlayerAtCell(myPos, this);
	if (pOther != NULL)
	{
		pOther->Kill(pGrid);
		pGrid->PrintErrorMessage("P" + to_string(pOther->GetPlayerNum()) + " was killed by collision! Click to continue...");
	}
}