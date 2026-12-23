#include "Game.h"

#include <iostream>

using namespace std;

Game::Game()
{
	// Start the game from round one.
	this->currentRound = 1;

	// Set the total number of rounds.
	this->totalRounds = 5;

	// Initialise both players' scores.
	this->computerScore = 0;
	this->humanScore = 0;

	// Shuffle the deck when a game is created.
	this->deck.shuffle();
}

void Game::play()
{
	cout << "Starting Flux Deck..." << endl;

	// Play rounds until the game is complete.
	while (this->currentRound <= this->totalRounds && this->currentRound * 2 <= this->deck.getCardCount())
	{
		cout << endl;
		cout << "--- Round " << this->currentRound << " ---" << endl;

		// Stop the game if the round cannot be completed.
		if (!this->playRound())
		{
			cout << "Game stopped due to an error." << endl;
			return;
		}

		// Move to the next round.
		this->currentRound++;
	}
	// Display the final game result.
	cout << endl;
	cout << "--- Final Result ---" << endl;
	cout << "Computer score: " << this->computerScore << endl;
	cout << "Human score: " << this->humanScore << endl;
	cout << endl;

	if (this->computerScore > this->humanScore)
	{
		cout << "Computer wins the game!" << endl;
	}
	else if (this->humanScore > this->computerScore)
	{
		cout << "Human wins the game!" << endl;
	}
	else
	{
		cout << "The game ends in a draw!" << endl;
	}
}

bool Game::playRound()
{
	// Calculate the card positions for the current round.
	size_t computerIndex = (this->currentRound - 1) * 2;
	size_t humanIndex = computerIndex + 1;

	// Get two different cards for each round.
	const Card* computerCard = this->deck.getCard(computerIndex);
	const Card* humanCard = this->deck.getCard(humanIndex);

	// Ensure both card pointers are valid before using them.
	if (computerCard == nullptr || humanCard == nullptr)
	{
		cout << "Error: Unable to retrieve the cards for this round." << endl;
		return false;
	}

	// Display the cards selected for the round.
	this->displayCard(computerCard, "Computer");
	this->displayCard(humanCard, "Human");

	// Convert the card letters into numerical value.
	int computerValue = this->getCardValue(computerCard->getValue());
	int humanValue = this->getCardValue(humanCard->getValue());

	// Get the charge of each card.
	bool computerCharge = computerCard->getCharge();
	bool humanCharge = humanCard->getCharge();

	// Display the current round.
	cout << "Round: " << this->currentRound << endl;

	// Apply the Stage 1 value adjustment.
	computerValue = Game::adjustCardValue(computerValue, this->currentRound);
	humanValue = Game::adjustCardValue(humanValue, this->currentRound);

	// Display the numerical values for testing.
	cout << "Computer value: " << computerValue << endl;
	cout << "Human value: " << humanValue << endl;

	// Check whether either card exceeds the Stage 1 limits.
	bool computerOutOfRange = computerValue < 1 || computerValue > 5;
	bool humanOutOfRange = humanValue < 1 || humanValue > 5;

	if (computerOutOfRange && humanOutOfRange)
	{
		cout << "Draw! Both cards are out of range." << endl;
		this->displayScores();
		return true;
	}
	else if (computerOutOfRange)
	{
		// Award one point to the human player.
		this->humanScore++;

		cout << "Human wins! Computer card is out of range." << endl;
		this->displayScores();
		return true;
	}
	else if (humanOutOfRange)
	{
		// Award one point to the computer
		this->computerScore++;

		cout << "Computer wins! Human card is out of range" << endl;
		this->displayScores();
		return true;
	}

	// Stage 2: Calculate the planetary suit bonuses.
	int computerBonus = this->getSuitBonus(
		computerCard->getSuit(),
		humanCard->getSuit()
	);

	int humanBonus = this->getSuitBonus(
		humanCard->getSuit(),
		computerCard->getSuit()
	);

	// Display the bonuses for testing.
	cout << "Computer suit bonus: +" << computerBonus << endl;
	cout << "Human suit bonus: +" << humanBonus << endl;

	// Apply the Stage 2 bonuses to the adjusted card values.
	computerValue += computerBonus;
	humanValue += humanBonus;

	// Display the updated values for testing.
	cout << "Computer final value: " << computerValue << endl;
	cout << "Human final value: " << humanValue << endl;

	// Compare the numerical values of both cards.
	if (computerValue > humanValue)
	{
		// Award one point to the computer.
		this->computerScore++;

		cout << "Computer wins!" << endl;
	}
	else if (humanValue > computerValue)
	{
		// Award one point to the human player.
		this->humanScore++;

		cout << "Human wins!" << endl;
	}
	else
	{
		// Stage 3: Compare card charges when values are equal.
		int chargeResult = Game::compareCharges(
			computerCharge,
			humanCharge,
			this->currentRound
		);

		if (chargeResult == 0)
		{
			// Award one point to each player.
			this->computerScore++;
			this->humanScore++;

			cout << "Draw! Both cards have the same charge." << endl;
		}
		else if (chargeResult == 1)
		{
			// Award one point to the computer.
			this->computerScore++;

			cout << "Computer wins by charge." << endl;
		}
		else
		{
			// Award one point to the human player.
			this->humanScore++;

			cout << "Human wins by charge." << endl;
		}
	}

	// Display the scores after the round.
	this->displayScores();

	return true;
}

int Game::adjustCardValue(int value, int round)
{
	// Decrease the card value during odd rounds.
	if (round % 2 != 0)
	{
		return value - 1;
	}

	// Increase the card value during even rounds.
	return value + 1;
}

int Game::getCardValue(char value) const
{
	switch (value)
	{
	case 'A':
		return 1;
	case 'B':
		return 2;
	case 'C':
		return 3;
	case 'D':
		return 4;
	case 'E':
		return 5;
	default:
		return 0;
	}
}

int Game::getSuitBonus(const string& playerSuit, const string& opponentSuit)
{
	const string suits[5] = {
		"Mercury", "Venus", "Mars", "Jupiter", "Saturn"
	};

	int playerIndex = -1;
	int opponentIndex = -1;

	// Find the position of each suit.
	for (int i = 0; i < 5; i++)
	{
		if (playerSuit == suits[i])
		{
			playerIndex = i;
		}

		if (opponentSuit == suits[i])
		{
			opponentIndex = i;
		}
	}

	// Return no bonus if either suit is invalid.
	if (playerIndex == -1 || opponentIndex == -1)
	{
		return 0;
	}

	// Calculate the circular distance between the suits.
	int distance = (opponentIndex - playerIndex + 5) % 5;

	if (distance == 1 || distance == 2)
	{
		return distance;
	}
	return 0;
}

bool Game::getWinningCharge(int round)
{
	// Positive charge wins in even rounds.
	// Negative charge wins in odd rounds.
	return round % 2 == 0;
}

int Game::compareCharges(bool computerCharge, bool humanCharge, int round)
{
	// Return a draw if both cards have the same charge.
	if (computerCharge == humanCharge)
	{
		return 0;
	}

	// Determine which charge wins in the current round.
	bool winningCharge = Game::getWinningCharge(round);

	// Check whether the computer has the winning charge.
	if (computerCharge == winningCharge)
	{
		return 1;
	}

	// Otherwise, the human player wins.
	return 2;
}

void Game::displayScores() const
{
	cout << endl;
	cout << "--- Scoreboard ---" << endl;
	cout << "Computer: " << this->computerScore << endl;
	cout << "Human: " << this->humanScore << endl;
}

void Game::displayCard(const Card* card, const string& playerName) const 
{
	// Check that the card pointer is valid.
	if (card == nullptr)
	{
		cout << playerName << ": No card available." << endl;
		return;
	}

	// Display the player's card.
	cout << playerName << ": " << card->getValue()
		<< " of " << card->getSuit() << endl;
}