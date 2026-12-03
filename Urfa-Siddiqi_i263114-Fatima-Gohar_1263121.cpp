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
const string Color_names[4]= { "Blue" , "Cyan" , "Magenta", "Yellow" };
const int Color_codes[4] = {  BLUE , CYAN , MAGENTA , YELLOW};
const string Suit_names[4]={"Spades","Hearts","Diamonds","Clubs"};

//COMMON 

// Change the text and background colour of the console
void setColor(int textColor, int bgColor);
// Clear the console screen
void clearScreen();
// Return the suit: 0 = Spades, 1 = Hearts, 2 = Diamonds, 3 = Clubs
int getSuit(int card);
// Return the value of a card: 0 = Ace, 1 = Two ... 12 = King
int getValue(int card);

//helper part 1
void swap(int &a, int &b);
void bubble_sort(int arr[], int arr_size);
int max(int arr[], int arr_size);

void into(int from[], int to[], int from_size = 0, int to_size = 0);
void printValue(int card);
void printSuit(int card);
void printPadding(int card);
void printCard(int card, int borderColor);
int find(int n, int arr[], int arr_size[]);
int hand_color(bool can_play);
void wait_enter();
bool Choose_mode();
bool greater_than(int value, int arr[], int arr_size);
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


//helper  part 2
int main_menu();



int play_card(int hand[], bool legal[], int &handSize, int top_card);

int turn(int player_num, int round_num,int &top_card, int &pendingDraw, bool &pendingSkip, int &demandSuit,	string names[], int colors[], bool isComputer[], int scores[], int hand[], int hand_sizes[], int deck[], int &deckSize, int discardPile[], int &discardSize);


int new_round(string names[], int colors[], bool isComputer[], int scores[], int startPlayer, bool new_game = false);

void playGame(bool vsComputer);

//--------------------MAIN-----------------------------------------
int main()
{
	srand(time(0));
	int choice = 0;

	while (choice != 4)
	{
		choice = main_menu();
		switch (choice)
		{
		case 1:
		{
			bool vsComputer = Choose_mode();
			playGame(vsComputer);
			break;
		}
		case 2:
			showLeaderboard();
			break;
		case 3:
			showInstructions();
			break;
		case 4:
			cout << " Thank you for playing!" << endl;
			break;
		}
	}

	return 0;
}
//--------------------MAIN_END-------------------------------------

//helper
void showRoundResult(int roundNum, int winner, int loser, bool wonBySeven, string names[], int colors[], int loserHand[], int loserHandSize, int roundPoints, int scores[])
{
	clearScreen();
	setColor(WHITE, BLACK);
	cout << " " << setfill('=') << setw(50) << "" << setfill(' ') << endl;
	cout << setw(20) << "" << "ROUND " << roundNum << " RESULT" << endl;
	cout << " " << setfill('=') << setw(50) << "" << setfill(' ') << endl;

	setColor(Color_codes[colors[winner]], BLACK);
	cout << " " << names[winner];
	setColor(WHITE, BLACK);
	if (wonBySeven)
		cout << " played 7H and wins the round!\n\n";
	else
		cout << " played the last card and wins the round!\n\n";

	cout << " Cards left in ";
	setColor(Color_codes[colors[loser]], BLACK);
	cout << names[loser];
	setColor(WHITE, BLACK);
	cout << "'s hand:\n";

	bool showGrey[MAX_HAND] = {};
	printHand(loserHand, loserHandSize, showGrey);

	cout << " ";
	for (int i = 0; i < loserHandSize; i++)
	{
		cout << getCardPoints(loserHand[i]);
		if (i < loserHandSize - 1)
			cout << " + ";
	}
	cout << " = " << roundPoints << " points\n\n";

	cout << " " << left << setw(15) << "Player" << setw(15) << "This round" << "Total" << endl;
	for (int i = 0; i < 2; i++)
	{
		setColor(Color_codes[colors[i]], BLACK);
		cout << " " << left << setw(15) << names[i];
		setColor(WHITE, BLACK);
		int pts = (i == loser) ? roundPoints : 0;
		cout << right << setw(6) << pts << setw(14) << scores[i] << endl;
	}

	cout << "\n Press Enter to continue...";
	wait_enter();
}
void showPassScreen(string nextName, int nextColor)
{
	clearScreen();
	cout << "\n Pass the computer to ";
	setColor(Color_codes[nextColor], BLACK);
	cout << nextName;
	setColor(WHITE, BLACK);
	cout << ".\n ";
	setColor(Color_codes[nextColor], BLACK);
	cout << nextName;
	setColor(WHITE, BLACK);
	cout << ", press Enter when you are ready...";
	wait_enter();
}
void print_indented_card(int card, int border_color, int sp)
{
	// Set the border colour for the card.
    setColor(border_color, BLACK);

    // Add spaces to position the card.
    for(int i=0; i<sp; i++)
        cout<<" ";
    cout<<" +-----+"<<endl;

    for(int i=0; i<sp; i++)
        cout<<" ";
    cout<<" | ";

    // Display the card value using Sir's common function.
    printValue(card);

    if(getSuit(card)==HEARTS || getSuit(card)==DIAMONDS)
        setColor(LIGHT_RED, BLACK);

    // Display the card suit using Sir's common function.
    printSuit(card);

    setColor(border_color, BLACK);
    
    // Add the required spacing using Sir's common function.
    printPadding(card);
    cout<<endl;

    for(int i=0; i<sp; i++)
        cout<<" ";
    cout<<" +-----+"<<endl;

    setColor(WHITE, BLACK);
}
void showGameOver(string names[], int colors[], bool isComputer[], int scores[])
{
	clearScreen();
	int loser = (scores[0] >= LIMIT) ? 0 : 1;
	int winner = (loser + 1) % 2;

	setColor(WHITE, BLACK);
	cout << " " << setfill('=') << setw(50) << "" << setfill(' ') << endl;
	cout << setw(21) << "" << "GAME OVER" << endl;
	cout << " " << setfill('=') << setw(50) << "" << setfill(' ') << endl;

	setColor(Color_codes[colors[loser]], BLACK);
	cout << " " << names[loser];
	setColor(WHITE, BLACK);
	cout << " reached 502 points and is eliminated.\n\n";

	cout << " Final standings\n";
	cout << " 1st  ";
	setColor(Color_codes[colors[winner]], BLACK);
	cout << left << setw(14) << names[winner];
	setColor(WHITE, BLACK);
	cout << "total  " << scores[winner] << endl;

	cout << " 2nd  ";
	setColor(Color_codes[colors[loser]], BLACK);
	cout << left << setw(14) << names[loser];
	setColor(WHITE, BLACK);
	cout << "total  " << scores[loser] << "\n\n";

	if (isComputer[winner])
	{
		setColor(YELLOW, BLACK);
		cout << " The Computer won, so the leaderboard is not changed.\n";
	}
	else
	{
		saveWinner(names[winner], scores[winner]);
		setColor(LIGHT_GREEN, BLACK);
		cout << " " << names[winner] << "'s score has been saved to the leaderboard!\n";
	}

	setColor(WHITE, BLACK);
	cout << "\n Press Enter to return to the main menu...";
	wait_enter();
}
int play_card(int hand[], bool legal[], int &handSize, int top_card)
{
	cout << "Choose a card (1-" << handSize << ") or 0 to draw: ";
	int card_num = readChoice(0, handSize);

	while (card_num != 0 && !legal[card_num - 1])
	{
		setColor(MAGENTA, BLACK);
		cout << "You can't play ";
		printValue(hand[card_num - 1]);
		printSuit(hand[card_num - 1]);
		cout << " on ";
		printValue(top_card);
		printSuit(top_card);
		cout << ". Try again: ";
		setColor(WHITE, BLACK);
		card_num = readChoice(0, handSize);
	}

	setColor(WHITE, BLACK);
	return card_num - 1; // -1 means draw
}
bool greater_than(int value, int arr[], int arr_size)
{
	for (int i = 0; i < arr_size; i++)
	{
		if (arr[i]>value)
		{
			return true;
		}
	}
	return false;
}
void wait_enter()
{
	cin.ignore(1000,'\n');
	cin.get();
}

void into(int from[], int to[], int from_size, int to_size )
{
	for (int i = 0; i < abs(from_size - to_size); i++)
	{
		to[i] = from[i];
	}
	
}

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

int max(int arr[], int arr_size)
{
	int highest = arr[0];
	for (int i = 0; i < arr_size; i++)
	{
		if (arr[i]> highest)
		{
			highest = arr[i];
		}
		
	}
	return highest;
}

void swap(int &a, int &b)
{
	int temp = a;
	a = b;
	b = temp;
}

void printSuit(int card) {
    int suit = getSuit(card);

    if (suit == SPADES)
        cout << "S";
    else if (suit == HEARTS)
        cout << "H";
    else if (suit == DIAMONDS)
        cout << "D";
    else
        cout << "C"; // The remaining suit is Clubs.

    // If the symbols do not display, use S, H, D, and C instead.
}

void printValue(int card) 
{
    int value = getValue(card);

    if (value == 0)
        cout << "A"; // Value 0 represents an Ace.
    else if (value == 10)
        cout << "J"; // Value 10 represents a Jack.
    else if (value == 11)
        cout << "Q"; // Value 11 represents a Queen.
    else if (value == 12)
        cout << "K"; // Value 12 represents a King.
    else
        cout << value + 1; // Number cards are stored one lower than their face.
}

void printPadding(int card) 
{
    if (getValue(card) == 9)
        cout << " |";
    else
        cout << "  |";
}

void printCard(int card, int borderColor) 
{
    setColor(borderColor, BLACK); // Use the border color for the border and rank.
    cout << " +-----+\n | ";

    printValue(card); // Print A, 2-10, J, Q, or K.

    // Switch to red before printing a heart or diamond symbol.
    if (getSuit(card) == HEARTS || getSuit(card) == DIAMONDS)
        setColor(LIGHT_RED, BLACK);
    printSuit(card);

    // Restore the border color, close the card, then reset the console color.
    setColor(borderColor, BLACK);
    printPadding(card);
    cout << "\n +-----+\n";
    setColor(WHITE, BLACK);
}

int find(int n, int arr[], int arr_size)
{
	for (int i = 0; i < arr_size; i++)
	{
		if (arr[i] == n)
		{
			return i;
		}
		
	}
	return -1;
}
bool Choose_mode()
{
    cout<<right<<setw(30)<<"START A NEW GAME"<<endl;
    cout<<" "<<setfill('-')<<setw(46)<<""<<setfill(' ')<<endl;
    
    setColor(LIGHT_RED , BLACK);
	cout << " 1.";
	setColor(WHITE,BLACK);
    cout<<"  Vs Player   (2 people share this computer)"<<endl;
    
	setColor(LIGHT_RED , BLACK);
	cout << " 2.";
	setColor(WHITE,BLACK);
    cout<<"  Vs Computer (you against the computer)"<<endl;
    cout<<endl;
    cout<<" Enter your choice (1-2): ";
    
    return readChoice(1,2)==2;
}	

int hand_color(bool can_play)
{
	if(can_play)
	{
		return LIGHT_GREEN;
	}
	return GREY;
}

int main_menu()
{
	clearScreen();

	cout<<" "<<setfill('=')<<setw(46)<<""<<setfill(' ')<<endl;
	cout<<setw(12)<<(" ")<<"WELCOME TO 502 CARD GAME"<<endl;
	cout<<" "<<setfill('=')<<setw(46)<<""<<setfill(' ')<<endl;
	
	cout<<" 1. Start New Game"<<endl;
	cout<<" 2. View Leaderboard"<<endl;
	cout<<" 3. Instructions"<<endl;
	cout<<" 4. Exit"<<endl;
	
	cout<<endl;
	cout<<" Enter your choice (1-4): ";
	
	int choice = readChoice(1,4);
	clearScreen();
	return choice;
}
int turn(int player_num, int round_num, int &top_card, int &pendingDraw, bool &pendingSkip, int &demandSuit, string names[], int colors[], bool isComputer[], int scores[], int hand[], int hand_sizes[], int draw_deck[], int &draw_deckSize, int discardPile[], int &discardSize)
{
	clearScreen();
	int &handSize = hand_sizes[player_num];

	// --- COMPUTER TURN ---
	if (isComputer[player_num])
	{
		int pos = chooseComputerCard(hand, handSize, top_card, demandSuit, pendingDraw, pendingSkip);
		if (pos == 0) // Computer draws or accepts penalty/skip
		{
			if (pendingSkip)
			{
				pendingSkip = false;
			}
			else if (pendingDraw > 0)
			{
				for (int i = 0; i < pendingDraw; i++)
				{
					int drawn = drawCard(draw_deck, draw_deckSize, discardPile, discardSize);
					if (drawn != -1)
						hand[handSize++] = drawn;
				}
				pendingDraw = 0;
			}
			else
			{
				int drawn = drawCard(draw_deck, draw_deckSize, discardPile, discardSize);
				if (drawn != -1)
					hand[handSize++] = drawn;
			}
			return 0;
		}

		int card_index = pos - 1;
		int card = hand[card_index];

		// Remove played card from hand
		for (int i = card_index; i < handSize - 1; i++)
		{
			hand[i] = hand[i + 1];
		}
		handSize--;

		top_card = card;
		discardPile[discardSize++] = card;

		if (handSize == 0 && (getValue(card) == TWO || card == ACE_OF_SPADES || (pendingDraw == 5 && getValue(card) == ACE)))
		{
			applyCardEffect(card, NO_DEMAND, pendingDraw, pendingSkip, demandSuit);
		}

		if (card == SEVEN_OF_HEARTS || handSize == 0)
		{
			return -1;
		}

		int suit = (getValue(card) == JACK) ? chooseComputerSuit(hand, handSize) : NO_DEMAND;
		applyCardEffect(card, suit, pendingDraw, pendingSkip, demandSuit);
		return 0;
	}

	// --- HUMAN TURN ---
	showScoreboard(names, colors, scores, hand_sizes, round_num, player_num);
	showTopCard(top_card, draw_deckSize, pendingDraw, pendingSkip, demandSuit);

	int legal_count = 0;
	bool legal[MAX_HAND] = {};
	for (int i = 0; i < handSize; i++)
	{
		legal[i] = isLegalCard(hand[i], top_card, demandSuit, pendingDraw, pendingSkip);
		if (legal[i])
			legal_count++;
	}

	if (legal_count > 0)
	{
		printHand(hand, handSize, legal);
		int card_index = play_card(hand, legal, handSize, top_card);
		if (card_index == -1) // Player chose 0 (draw / accept penalty or skip)
		{
			if (pendingSkip)
			{
				pendingSkip = false;
			}
			else if (pendingDraw > 0)
			{
				for (int i = 0; i < pendingDraw; i++)
				{
					int drawn = drawCard(draw_deck, draw_deckSize, discardPile, discardSize);
					if (drawn != -1)
						hand[handSize++] = drawn;
				}
				pendingDraw = 0;
			}
			else
			{
				int drawn = drawCard(draw_deck, draw_deckSize, discardPile, discardSize);
				if (drawn != -1)
					hand[handSize++] = drawn;
			}
			return 0;
		}

		int card = hand[card_index];

		// Remove played card from hand
		for (int i = card_index; i < handSize - 1; i++)
		{
			hand[i] = hand[i + 1];
		}
		handSize--;

		// Update top card and discard pile
		top_card = card;
		discardPile[discardSize++] = card;

		if (handSize == 0 && (getValue(card) == TWO || card == ACE_OF_SPADES || (pendingDraw == 5 && getValue(card) == ACE)))
		{
			applyCardEffect(card, NO_DEMAND, pendingDraw, pendingSkip, demandSuit);
		}

		if (card == SEVEN_OF_HEARTS || handSize == 0)
		{
			return -1;
		}

		int suit = NO_DEMAND;
		if (getValue(card) == JACK)
		{
			for (int i = 0; i < 4; i++)
				cout << i + 1 << " = " << Suit_names[i] << endl;
			cout << "Choose a suit: ";
			suit = readChoice(1, 4) - 1;
		}
		applyCardEffect(card, suit, pendingDraw, pendingSkip, demandSuit);
	}
	else
	{
		if (pendingSkip)
		{
			pendingSkip = false;
		}
		else if (pendingDraw > 0)
		{
			for (int i = 0; i < pendingDraw; i++)
			{
				int drawn = drawCard(draw_deck, draw_deckSize, discardPile, discardSize);
				if (drawn != -1)
					hand[handSize++] = drawn;
			}
			pendingDraw = 0;
		}
		else
		{
			int drawn = drawCard(draw_deck, draw_deckSize, discardPile, discardSize);
			if (drawn != -1)
				hand[handSize++] = drawn;
		}
	}

	return 0;
}
int new_round(string names[], int colors[], bool isComputer[], int scores[], int startPlayer, bool new_game)
{
	clearScreen();
	static int round_num = 0;
	if (new_game)
		round_num = 0;
	round_num++;

	int player = startPlayer;
	int pending_draw = 0, demand_suit = NO_DEMAND;
	bool pending_skip = false;
	int draw_deck[DECK_SIZE];
	int deck_size = DECK_SIZE, hand_sizes[2] = {};

	createDeck(draw_deck, deck_size);
	shuffleDeck(draw_deck, deck_size);

	int hands[2][MAX_HAND] = { {}, {} };
	int discard[DECK_SIZE], discard_size = 0;

	// Deal 7 cards one at a time
	for (int j = 0; j < START_CARDS; j++)
	{
		for (int i = 0; i < PLAYERS; i++)
		{
			hands[i][hand_sizes[i]++] = drawCard(draw_deck, deck_size, discard, discard_size);
		}
	}

	int top = drawCard(draw_deck, deck_size, discard, discard_size);
	discard[discard_size++] = top;

	int winner = player;
	bool roundOver = false;

	// --- SECTION 5.4: STARTING CARD EFFECTS ---
	if (top == SEVEN_OF_HEARTS)
	{
		if (scores[0] < scores[1])
			winner = 0;
		else if (scores[1] < scores[0])
			winner = 1;
		else
			winner = startPlayer;
		roundOver = true;
	}
	else if (getValue(top) == JACK)
	{
		if (isComputer[player])
		{
			demand_suit = chooseComputerSuit(hands[player], hand_sizes[player]);
		}
		else
		{
			showScoreboard(names, colors, scores, hand_sizes, round_num, player);
			showTopCard(top, deck_size, pending_draw, pending_skip, demand_suit);
			cout << " Starting card is a Jack! " << names[player] << ", choose the suit:\n";
			for (int i = 0; i < 4; i++)
				cout << " " << i + 1 << " = " << Suit_names[i] << endl;
			cout << " Enter your choice (1-4): ";
			demand_suit = readChoice(1, 4) - 1;
		}
		player = (player + 1) % 2; // Second player follows the demanded suit
	}
	else
	{
		applyCardEffect(top, NO_DEMAND, pending_draw, pending_skip, demand_suit);
	}

	// --- MAIN ROUND LOOP ---
	if (!roundOver)
	{
		while (turn(player, round_num, top, pending_draw, pending_skip, demand_suit, names, colors, isComputer, scores, hands[player], hand_sizes, draw_deck, deck_size, discard, discard_size) != -1)
		{
			player = (player + 1) % 2;
			if (!isComputer[0] && !isComputer[1])
				showPassScreen(names[player], colors[player]);
		}
		winner = player;
	}

	int loser = (winner + 1) % 2;

	// --- GOING OUT ON A PENALTY CARD ---
	if (!roundOver && pending_draw > 0 && top != SEVEN_OF_HEARTS)
	{
		for (int i = 0; i < pending_draw; i++)
		{
			int drawn = drawCard(draw_deck, deck_size, discard, discard_size);
			if (drawn != -1)
				hands[loser][hand_sizes[loser]++] = drawn;
		}
	}

	int roundPoints = 0;
	for (int i = 0; i < hand_sizes[loser]; i++)
	{
		roundPoints += getCardPoints(hands[loser][i]);
	}
	scores[loser] += roundPoints;

	bool wonBySeven = (top == SEVEN_OF_HEARTS);
	showRoundResult(round_num, winner, loser, wonBySeven, names, colors, hands[loser], hand_sizes[loser], roundPoints, scores);

	return winner;
}

void playGame(bool vsComputer)
{
	string names[PLAYERS] = {};
	int colors[PLAYERS] = {};
	bool isComputer[PLAYERS] = { false, vsComputer };
	int scores[PLAYERS] = { 0, 0 };

	setupPlayers(names, colors, isComputer, vsComputer);

	int starter = 0;
	starter = new_round(names, colors, isComputer, scores, starter, true);

	while (!(greater_than(LIMIT - 1, scores, PLAYERS)))
	{
		starter = new_round(names, colors, isComputer, scores, starter);
	}

	showGameOver(names, colors, isComputer, scores);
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
			return find(SEVEN_OF_HEARTS, hand, handSize)+1;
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
    	return 0;
	return find(legal_cards[0], hand, handSize) +1;
}


int chooseComputerSuit(int hand[], int handSize)
{
	int i, suits[4]={0};
	for(int i =0; i< handSize; i++)
	{
		suits[hand[i]/13]++;
	}
	int highest_count = max(suits, 4);
	for (i = 0; i < 4; i++)
	{
		if(suits[i] == highest_count)
			break;
	}
	
	return i;
}

//Student 2

int readChoice(int low,int high)
{
	int choice;
	cin>>choice;
	
	while(cin.fail() || choice<low || choice>high)
	{
		cin.clear();
		cin.ignore(1000,'\n');
		setColor(MAGENTA, BLACK);
		cout<<"Please enter a number from "<<low<< " to " << high <<": ";
		cin>>choice;
	}
	return choice;
}


void showInstructions()
  {
    cout<<" "<<setfill('-')<<setw(46)<<""<<setfill(' ')<<endl;
    cout<<" "<<right<<setw(30)<<"INSTRUCTIONS"<<endl;
    cout<<" "<<setfill('-')<<setw(46)<<""<<setfill(' ')<<endl;
    setColor(LIGHT_RED, BLACK);
	cout << " 1.";
	setColor(WHITE, BLACK);
	cout<<" Each player gets 7 cards. Empty your hand to win."<<endl;
	
	setColor(LIGHT_RED, BLACK);
	cout << " 2.";
	setColor(WHITE, BLACK);
	cout<<" Match the top card by suit or value, or press 0 to draw."<<endl;
	
    setColor(LIGHT_RED, BLACK);
	cout << " 3.";
	setColor(WHITE, BLACK);
	cout<<" J  : Play on any card and choose the next suit."<<endl;
	
	setColor(LIGHT_RED, BLACK);
	cout << " 4.";
	setColor(WHITE, BLACK);
	cout<<" 2  : Next player draws 2 (answer with a 2)."<<endl;
	
	setColor(LIGHT_RED, BLACK);
	cout << " 5.";
	setColor(WHITE, BLACK);
	cout<<" Ace of Spades";
	cout<<" : Next player draws 5 (answer with any Ace)."<<endl;
    
	setColor(LIGHT_RED, BLACK);
	cout << " 6.";
	setColor(WHITE, BLACK);
	cout<<" 8  : Next player is skipped (answer with an 8)."<<endl;
	 
	setColor(LIGHT_RED, BLACK);
	cout << " 7.";        
	setColor(WHITE, BLACK);
	cout<<" Seven of Hearts";
	cout<<" : Play it and you win the round at once!"<<endl;
    
    setColor(LIGHT_RED, BLACK);
	cout << " 8.";
	setColor(WHITE, BLACK);
	cout<<" Cards left in your hand are added to your total."<<endl;
	
	setColor(WHITE, BLACK);
	cout<<" 9. Reach 502 points and you lose the game."<<endl;

	cout<<" "<<setfill('-')<<setw(46)<<""<<setfill(' ')<<endl;
    cout<<" (Press Enter to return to the Main Menu...)"<<endl;
    wait_enter();
}

	
void showcolor(bool taken[])	
{
	for (int i=0 ; i<4 ; i++)
	{
		if (taken[i])
		{
		 setColor(GREY,BLACK);
		 cout<<" "<<i+1<< ". "<<Color_names[i]<<" (taken)   ";	
		}
		else
		{
			setColor(Color_codes[i], BLACK);
			cout<<" "<<i+1<< ". "<<Color_names[i]<<" ";
			
		}
		setColor(WHITE,BLACK);
	}
	cout<<endl;
}	


	
	
void setupPlayers(string names[], int colors[],bool isComputer[], bool vsComputer)
{
	cout<<endl;
	bool taken[4] = { false , false , false , false };
	
	isComputer[0]= false;
	
	cout<<" Enter name for Player1 (one word): ";
	cin>>names[0];
	
	cout<<" Choose a colour for "<<names[0]<<":"<<endl;
	showcolor(taken);
	
    cout<<" Enter your choice (1-4): ";	
    colors[0]=readChoice(1,4)-1;
    taken[colors[0]] = true;
    cout<<endl;
    if (vsComputer)
    {
    	isComputer[1]=true;
    	names[1]="Computer";

    	int c =0;
    	
    	while(taken[c]==true)
    	{
    		c++;
		}
		colors[1]=c;

	 
		 	taken[c]=true;	
	}
    else
    {
    	isComputer[1]=false;
        cout<<" Enter name for Player2 (one word): ";  
		cin>>names[1];
		
		while(names[1]==names[0])
		{
			setColor(LIGHT_RED , BLACK);
			cout<< " That name is already taken. ";
			setColor(WHITE,BLACK);
			cout<<" Enter a different name: ";
			cin>>names[1];
	    }  
		cout<<" Choose a colour for "<<names[1]<<":"<<endl;
		showcolor(taken);
		
        cout<<" Enter your choice (1-4): ";	
        int pick=readChoice(1,4)-1;	
		while(taken[pick])
		{
			setColor(LIGHT_RED , BLACK);
			cout<< " That colour is already taken. ";
			setColor(WHITE,BLACK);
			cout<<" Choose another (1-4): ";
			pick=readChoice(1,4)-1; 		
		}	
		colors[1]=pick;
		taken[pick]=true;				
	}
	cout<<endl;
	cout<< " Players ready: ";
	
	setColor(Color_codes[colors[0]], BLACK);
	cout<<names[0];
	
    setColor(WHITE, BLACK);
    cout<<" vs ";
    
	setColor(Color_codes[colors[1]], BLACK);
	cout<<names[1];  
	
    setColor(WHITE, BLACK);
    cout<<". Press Enter to deal...";
	
	wait_enter();	  
}

void showScoreboard(string names[], int colors[], int totals[], int handSize[], int roundNumber, int currentPlayer)
{
	setColor(WHITE, BLACK);
	cout<<setfill('=')<<setw(51)<<" "<<setfill(' ')<<endl;
	cout<<"   502 CARD GAME"<<right<<setw(30)<<"ROUND "<<roundNumber<<endl;
	cout<<setfill('=')<<setw(51)<<" "<<setfill(' ')<<endl;
		
	cout<<"    "<<left<<setw(14)<<"Player"<<setw(10)<<"Total"<<"Cards in hand"<<endl;
	
	for (int i=0;i<2;i++)
	{
		setColor(BRIGHT_WHITE, BLACK);
		
		if(i==currentPlayer)
		{
		    setColor(Color_codes[colors[i]], BLACK);		
			cout<<" >> ";	
		}
		else
		{
			cout<<"    ";
		}
		
	setColor(Color_codes[colors[i]], BLACK);	
	cout<<left<<setw(14)<<names[i];

	setColor(WHITE, BLACK);	
	cout<<right<<setw(5)<<totals[i]<<setw(12)<<handSize[i]<<endl;	
	}
	setColor(WHITE, BLACK);
	cout<<setfill('-')<<setw(51)<<" "<<setfill(' ')<<endl;		
}
	

void showTopCard(int topCard, int deckSize,int pendingDraw, bool pendingSkip, int demandSuit)
{
	setColor(WHITE, BLACK);		
	cout<<left<<setw(12)<<" Draw pile:  "<<deckSize<<setw(17)<<" cards"<<"Top card:"<<endl;
	print_indented_card(topCard,BRIGHT_WHITE, 14+17);
	if (pendingDraw > 0 )
	{
		setColor(YELLOW, BLACK);
		
		if(pendingDraw==5)
		{	
		    cout<<"PENALTY: Play an Ace to pass it on, or press 0 to draw 5 cards. "<<endl;
    	}
       	else
    	{
      	    cout<<"PENALTY: Play a 2 to pass it on, or press 0 to draw "<<pendingDraw<<" cards."<<endl;	
	    }
	}
	if(pendingSkip)
	{
	    setColor(YELLOW, BLACK);			
		cout<<"SKIP: Play an 8 to pass it back, or press 0 to accept the skip."<<endl;
	}

	if(demandSuit != NO_DEMAND)
	{
		setColor(YELLOW, BLACK);	
		cout<<"JACK DEMAND: Play a ";
		
        if(demandSuit == SPADES)
            cout<<"Spade";
        else if(demandSuit == HEARTS)
            cout<<"Heart";
        else if(demandSuit == DIAMONDS)
            cout<<"Diamond";
        else
            cout<<"Club";

        cout<<", a Jack or 7 of Hearts, or press 0 to draw."<<endl;
	}
	setColor(WHITE,BLACK);	

}



void printHand(int hand[], int handSize, bool legal[])
{
	for(int s=0;s<handSize;s+=10)
	{
	    int end;
		end=s+10;
		
		if(end>handSize)
		{
	    	end=handSize;
		} 
	    
	    for(int i=s;i<end;i++)
	    {
		   int cardcolor=hand_color(legal[i]);
           
           setColor(cardcolor,BLACK);
           cout<<" +-----+";
       }
       cout<<endl;

	   for(int i=s;i<end;i++)
	   { 	
	       int cardcolor=hand_color(legal[i]);
	       setColor(cardcolor,BLACK);
	       
	       cout<<" | ";
	       printValue(hand[i]); 
	       
       if (getSuit(hand[i]) == HEARTS || getSuit(hand[i]) == DIAMONDS)	       
	    {
		       setColor(LIGHT_RED,BLACK);
	        }
	       printSuit(hand[i]);
	       
	       setColor(cardcolor,BLACK);		       
	       printPadding(hand[i]);
	   }
	   cout<<endl;
	   
	   setColor(WHITE,BLACK);	   
	   for(int i=s;i<end;i++)
	   {
	       int cardcolor=hand_color(legal[i]);
           setColor(cardcolor,BLACK);   	       
           cout<<" +-----+";	   	
	   }
	   cout<<endl;	
	   setColor(WHITE,BLACK);
       
	    for(int i=s;i<end;i++)
	    {
	    	cout<<" ["<<i+1<<"] ";
	    	
	    	if(i+1<10)
	    	{
	    		cout<<"    ";
			}
			else
			{
				cout<<"   ";
			}
		}
		cout<<endl;	   
    }
} 

void showLeaderboard()
{
   cout<<" "<<setfill('=')<<setw(46)<<""<<setfill(' ')<<endl;
   cout<<right<<setw(17)<<"LEADERBOARD"<<setw(28)<<"(lowest total is best)"<<endl;
   cout<<" "<<setfill('=')<<setw(46)<<""<<setfill(' ')<<endl;
   
   cout<<setw(7)<<"Rank"<<setw(7)<<"Name"<<setw(23)<<"Score"<<endl;
   cout<<setw(7)<<"----"<<setw(7)<<"----";
   cout<<"----------------";
   cout<<setw(7)<<"-----"<<endl;

   ifstream file("highscores.txt");
   
   if (!file)
   {
    cout<<" No scores yet"<<endl;
   }
   else
   {
    	string name;
    	int score;
   
    	int rank=1;
    	while (file>>name && file>>score)
    	{
    		cout<<setw(7)<<rank<<setw(7)<<name<<setw(23)<<score<<endl;
    		rank++; 	
    	}
    	if(rank==1)
    	{
   			cout<<" No scores yet"<<endl;
    	}
    	file.close();
	}
   cout<<"\nPress Enter to return to Main Menu...";
   wait_enter();	
}

void saveWinner( string winnerName, int winnerScore)
{
	string names[11];
	int scores[11];
    ifstream file("highscores.txt");	// read data from file
	
	int count=0;
	while( count<10 && file>>names[count] && file>>scores[count])
	{
		count++;
	}
	file.close();
	
	names[count]=winnerName;
	scores[count]=winnerScore;
	count++;
	
	for(int i=0;i<count-1;i++)
	{
	    for(int j=0;j<count-i-1;j++)
	    {
		   if(scores[j]>scores[j+1])
	    	{
			    int temp=scores[j];
			    scores[j]=scores[j+1];
		    	scores[j+1]=temp;
		    	
			    string tname=names[j];
			    names[j]=names[j+1];
		    	names[j+1]=tname;		    	
		    }
     	}		
	}
	
	ofstream outfile("highscores.txt"); // write data in file
	if(count>10)
	{
		count=10;
	}
	
	for( int i=0;i<count;i++)
	{
        outfile<<names[i]<<" "<<scores[i]<<endl;	
	}
	outfile.close();
}



