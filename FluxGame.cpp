#include "FluxGame.h"

#include <iostream>

using namespace std;

FluxGame::FluxGame()
{
	// Start the game from round one.
	this->currentRound = 1;

	// Shuffle the deck when a game is created.
	this->deck.shuffle();
}

void FluxGame::play()
{
	cout << "Starting Flux Deck..." << endl;

	// Get the first two cards from the shuffled deck.
	const Card* computerCard = this->deck.getCard(0);
	const Card* humanCard = this->deck.getCard(1);

	// Display the cards selected for the round.
	cout << "Computer: " << computerCard->getValue()
		<< " of " << computerCard->getSuit() << endl;

	cout << "Human: " << humanCard->getValue()
		<< " of " << humanCard->getSuit() << endl;

	// Convert the card letters into numerical value.
	int computerValue = this->getCardValue(computerCard->getValue());
	int humanValue = this->getCardValue(humanCard->getValue());

	// Display the current round.
	cout << "Round: " << this->currentRound << endl;

	// Apply the Stage 1 value adjustment.
	if (this->currentRound % 2 != 0)
	{
		computerValue--;
		humanValue--;
	}
	else
	{
		computerValue++;
		humanValue++;
	}

	// Display the numerical values for testing.
	cout << "Computer value: " << computerValue << endl;
	cout << "Human Value: " << humanValue << endl;

	// Check whether either card exceeds the Stage 1 limits.
	bool computerOutOfRange = computerValue < 1 || computerValue > 5;
	bool humanOutOfRange = humanValue < 1 || humanValue > 5;

	if (computerOutOfRange && humanOutOfRange)
	{
		cout << "Draw! Both cards are out of range." << endl;
		return;
	}
	else if (computerOutOfRange)
	{
		cout << "Human wins! Computer card is out of range." << endl;
		return;
	}
	else if (humanOutOfRange)
	{
		cout << "Computer wins! Human card is out of range" << endl;
		return;
	}

	// Compare the numerical values of both cards.
	if (computerValue > humanValue)
	{
		cout << "Computer wins!" << endl;
	}
	else if (humanValue > computerValue)
	{
		cout << "Human wins!" << endl;
	}
	else
	{
		cout << "Draw!" << endl;
	}
}

int FluxGame::getCardValue(char value) const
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