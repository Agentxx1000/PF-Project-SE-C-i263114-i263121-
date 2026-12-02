#include<iostream>
#include<cstdlib>
#include<ctime>
#include<iomanip>
#include<string>
#include<fstream>
#include<windows.h>
using namespace std;

const int PLAYERS = 2; // the game always has 2 players
const int DECK_SIZE = 52; // cards in one deck
const int START_CARDS = 7; // cards dealt to each player
const int MAX_HAND = 52; // the most cards one hand can hold
const int LIMIT = 502; // 502 or more loses the game
const int MAX_SCORES = 10; // records kept in highscores.txt
const int SPADES = 0, HEARTS = 1, DIAMONDS = 2, CLUBS = 3; // suits
const int ACE = 0, TWO = 1, SEVEN = 6, EIGHT = 7, JACK = 10; // values
const int ACE_OF_SPADES = 0, SEVEN_OF_HEARTS = 19; // special cards
const int NO_DEMAND = -1; // no Jack demand is waiting
const int DRAW = 0; // 0 = draw / accept a penalty or skip
// Console colours (same numbers as the Card Printing example)
const int BLACK = 0, WHITE = 7, GREY = 8, LIGHT_GREEN = 10, LIGHT_RED = 12;
const int BLUE = 9, CYAN = 11, MAGENTA = 13, YELLOW = 14, BRIGHT_WHITE = 15;


//COMMON 

// Change the text and background colour of the console
void setColor(int textColor, int bgColor);
// Clear the console screen
void clearScreen();
// Return the suit: 0 = Spades, 1 = Hearts, 2 = Diamonds, 3 = Clubs
int getSuit(int card);
// Return the value of a card: 0 = Ace, 1 = Two ... 12 = King
int getValue(int card);

//helper
void swap(int &a, int &b);
void bubble_sort(int arr[], int arr_size);


//STUDENT 1

// Put the cards 0 to 51 into the deck
void createDeck(int deck[], int &deckSize);
// Mix the cards into a random order
void shuffleDeck(int deck[], int deckSize);
// Take the top card; refill from the discard pile if empty
int drawCard(int deck[], int &deckSize, int discardPile[], int &discardSize);
// Return true if the card can be played now
bool isLegalCard(int card, int topCard, int demandSuit, int pendingDraw, bool pendingSkip);
// Update the waiting effects after a card is played
void applyCardEffect(int card, int chosenSuit, int &pendingDraw, bool &pendingSkip, int &demandSuit);
// Return the penalty points of one card
int getCardPoints(int card);
// Pick a legal card (7♥ first, then the most points); return its position, or 0 to draw
int chooseComputerCard(int hand[], int handSize, int topCard, int demandSuit, int pendingDraw, bool pendingSkip);
// Return the suit the computer holds the most
int chooseComputerSuit(int hand[], int handSize);

//STUDENT 2

// Read a number between low and high (ask again if wrong)
int readChoice(int low, int high);
// Show the rules of the game
void showInstructions();
// Read the names and colours of both players
void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer);
// Show the round number, totals and card counts
void showScoreboard(string names[], int colors[], int totals[], int handSize[], int roundNumber, int currentPlayer);
// Show the draw pile count, top card and waiting effects
void showTopCard(int topCard, int deckSize, int pendingDraw, bool pendingSkip, int demandSuit);
// Print the hand side by side (green = can play, grey = cannot)
void printHand(int hand[], int handSize, bool legal[]);
// Read highscores.txt and show the top 10 
void showLeaderboard();
// Add a winner to highscores.txt (sorted, top 10 only)
void saveWinner(string winnerName, int winnerScore);



int main()
{
	srand(time(0));
	cout<<"Who am I"<<endl;
	return 0;
}

//helper
void bubble_sort(int arr[], int arr_size)
{
    for (int i = 0; i < arr_size - 1; i++)
    {
        for (int j = 0; j < arr_size - i - 1; j++)
        {
            if (arr[j] < arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }
    }
}

void swap(int &a, int &b)
{
	int temp = a;
	a = b;
	b = temp;
}

//Common

// Return the suit: 0 = Spades, 1 = Hearts, 2 = Diamonds, 3 = Clubs
int getSuit(int card)
{
	return card/13;
}
// Return the value of a card: 0 = Ace, 1 = Two ... 12 = King
int getValue(int card)
{
	return card % 13;
}
void clearScreen() 
{
    system("CLS");
}

void setColor(int textColor, int bgColor) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE); // Get the active console.
    SetConsoleTextAttribute(console, (bgColor << 4) | textColor); // Apply colors.
}

//Student 1
int drawCard(int deck[], int &deckSize, int discardPile[], int &discardSize)
{
	if(deckSize<1)
	{
		if(discardSize<=1)
		{
			return -1;
		}
		shuffleDeck(discardPile, discardSize - 1);
		for(int i= discardSize - 2; i >= 0 ; deckSize++, i--)
		{
			deck[deckSize] = discardPile[i];
			discardPile[i] = 0;
			discardSize--;
		}
	}
	
	return deck[--deckSize];
}

void shuffleDeck(int deck[], int deckSize)
{
	
	for(int i = deckSize-1; i > 0; i--)
	{
		int j = rand()%(i+1);
		
		swap(deck[i], deck[j]);
	}
}

void createDeck(int deck[], int &deckSize)
{
	deckSize = DECK_SIZE;
	for(int i = 0; i< deckSize; i++)
	{
		deck[i] = i;
	}
}

bool isLegalCard(int card, int topCard, int demandSuit, int pendingDraw, bool pendingSkip)
{
	
	if(pendingSkip)
	{
		if(card%13 == EIGHT)
			return true;
		return false;
	}
	
	if(pendingDraw >0)
	{
		if(card%13 == ACE && pendingDraw == 5)
			return true;
		else if((card%13 == TWO ) && (pendingDraw%2 == 0))
			return true;
		return false;
	}
	if(card == SEVEN_OF_HEARTS || card%13 == JACK)
		return true;
	
	if(demandSuit != NO_DEMAND)
	{
		if(card/13 == demandSuit)
			return true;
		return false;		
	}
	
	if((card %13 != topCard%13) && (card/ 13 != topCard/13))
		return false;
	return true;
}

void applyCardEffect(int card, int chosenSuit, int &pendingDraw, bool &pendingSkip, int &demandSuit)
{
	if(card%13 == EIGHT)
	{
		pendingSkip = true;
		demandSuit = NO_DEMAND;
		pendingDraw = 0;
	}
	else if (card%13 == JACK)
	{
		demandSuit = chosenSuit;
		pendingDraw = 0;
		pendingSkip = false;
	}
	else if (card%13 == TWO)
	{
		pendingDraw+=2;
		demandSuit = NO_DEMAND;
		pendingSkip = false;
	}
	else if(card == ACE_OF_SPADES)
	{
		pendingDraw = 5;
		demandSuit = NO_DEMAND;
		pendingSkip = false;
	}
	else if (pendingDraw == 5 && card%13 == ACE)
	{
		pendingDraw = 5;
		demandSuit = NO_DEMAND;
		pendingSkip = false;
	}
	
	else
	{
		pendingDraw = 0;
		demandSuit = NO_DEMAND;
		pendingSkip = false;
	}
	
	
}

int getCardPoints(int card)
{
	int points;
	int card_value = card % 13;
	if (card == SEVEN_OF_HEARTS || card == ACE_OF_SPADES)
	{
		points = 100;
	}
	else if (card_value == TWO || card_value == EIGHT || card_value==JACK)
	{
		points = 30;
	}
	else if (card_value == ACE)
	{
		points = 20;
	}
	else if (card_value == 9 || card_value == 11 || card_value == 12)
	{
		points = 10;
	}
	else
	{
		points =5;
	}
	
	return points;
}

int chooseComputerCard(int hand[], int handSize, int topCard, int demandSuit, int pendingDraw, bool pendingSkip)
{
	int legal_cards [MAX_HAND] = {0};
	int legal_count = 0;
	for(int i = 0; i < handSize; i++)
	{
		if(isLegalCard(hand[i], topCard, demandSuit, pendingDraw, pendingSkip))
		{
			legal_cards[legal_count] = hand[i];
			legal_count++;
		}
	}
	for (int i = 0; i < legal_count; i++)
	{
		if(legal_cards[i] == SEVEN_OF_HEARTS)
		{
			return SEVEN_OF_HEARTS;
		}
		for (int j = 0; j < i; j++)
		{
			if (getCardPoints(legal_cards[j]) < getCardPoints(legal_cards[i]))
			{
				swap(legal_cards[j] , legal_cards[i]);
			}
			
		}
		
	}
	if(legal_count == 0)
    	return -1;
	return legal_cards[0];
}


int chooseComputerSuit(int hand[], int handSize)
{
	int suits[4]={0};
	for(int i =0; i< handSize; i++)
	{
		suits[hand[i]/13]++;
	}
	bubble_sort(hand, handSize);
	return suits[0];
}

//Student 2


