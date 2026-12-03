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
	
	int ch;
	
	while(true)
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
		
		ch=readChoice(1,4);
		
		if (ch==1)
		{
			cout<<" Starting new game..."<<endl;
			
			string names[PLAYERS];
			int colors[PLAYERS];
			bool isComputer[PLAYERS];
			bool vsComputer=false;
			
			// Player hands and scores
			
			int currentPlayer=0;
			int roundNumber=1;
			int topCard;
			int pendingDraw=0;
			bool pendingSkip=false;
			int demandSuit=NO_DEMAND;
			bool gameOver=false;
			

			
		}
		else if (ch==2)
		{
			showLeaderboard();
		}
		else if (ch==3)
		{
			showInstructions();
		}
		else if(ch==4)
		{
			cout<<" Thankyou for playing!"<<endl;
			break;
		}
		return 0;
	}
}

//Common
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

void printValue(int card) {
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

// Print the suit using the classic Windows console character symbols.
void printSuit(int card) {
    int suit = getSuit(card);

    if (suit == SPADES)
        cout << char(6);
    else if (suit == HEARTS)
        cout << char(3);
    else if (suit == DIAMONDS)
        cout << char(4);
    else
        cout << char(5); // The remaining suit is Clubs.

    // If the symbols do not display, use S, H, D, and C instead.
}

// Keep card borders aligned; 10 already occupies two characters.
void printPadding(int card) {
    if (getValue(card) == 9)
        cout << " |";
    else
        cout << "  |";
}

// Print one card. borderColor is used for the border and rank:
// BRIGHT_WHITE for a normal card, LIGHT_GREEN for a card that can be played.
// Hearts and diamonds symbols are always red.
void printCard(int card, int borderColor) {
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

void showcolor(bool taken[]);
bool Choose_mode();
int hand_color(bool can_play);
void print_indented_card(int card, int border_color, int sp);

// Reads a number from the user and checks whether it is within the given range.
int readChoice(int low,int high)
{
	int choice;
	cin>>choice;
	
	while(cin.fail() || choice<low || choice>high)
	{
		// Clear the input error and remove invalid characters.
		cin.clear();
		cin.ignore(1000,'\n');

        // Ask the user to enter a valid choice.
        setColor(LIGHT_RED, BLACK);		
        cout << "Please enter a number from "<< low << " to " << high << ": ";
        
        setColor(WHITE, BLACK);        
		cin>>choice;
	}
	return choice;
}

// Displays the instructions and basic rules of the 502 card game.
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
	cout<<" J  : play on any card and choose the next suit."<<endl;
	
	setColor(LIGHT_RED, BLACK);
	cout << " 4.";
	setColor(WHITE, BLACK);
	cout<<" 2  : next player draws 2 (answer with a 2)."<<endl;
	
	setColor(LIGHT_RED, BLACK);
	cout << " 5.";
	
	setColor(WHITE, BLACK);
	
	cout << " ";
    printValue(ACE_OF_SPADES);
    printSuit(ACE_OF_SPADES);	

	cout<<" : next player draws 5 (answer with any Ace)."<<endl;
    
	setColor(LIGHT_RED, BLACK);
	cout << " 6.";
	setColor(WHITE, BLACK);
	cout<<" 8  : next player is skipped (answer with an 8)."<<endl;
	 
	setColor(LIGHT_RED, BLACK);
	cout << " 7.";        
	setColor(WHITE, BLACK);
	
	cout << " ";
    printValue(SEVEN_OF_HEARTS);
	
	setColor(LIGHT_RED, BLACK);
    printSuit(SEVEN_OF_HEARTS);
	setColor(WHITE, BLACK);
	    
	cout<<" : play it and you win the round at once!"<<endl;
    
    setColor(LIGHT_RED, BLACK);
	cout << " 8.";
	setColor(WHITE, BLACK);
	cout<<" Cards left in your hand are added to your total."<<endl;
	
	setColor(WHITE, BLACK);
	cout<<" 9. Reach 502 points and you lose the game."<<endl;

	cout<<" "<<setfill('-')<<setw(46)<<""<<setfill(' ')<<endl;
    cout<<" (Press Enter to return to the Main Menu...)"<<endl;
    cin.ignore(1000,'\n');
    cin.get();
}

const string Color_names[4]= { "Blue" , "Cyan" , "Magenta", "Yellow" };
const int Color_codes[4] = {  9 , 11 , 13 , 14 };
	
void showcolor(bool taken[])	
{
	for (int i=0 ; i<4 ; i++)
	{
		cout<<" ";
		if (taken[i])
		{
		 setColor(GREY,BLACK);
		 cout<<i+1<< ". "<<Color_names[i]<<" (taken)";	
		}
		else
		{
			setColor(Color_codes[i], BLACK);
			cout<<i+1<< ". "<<Color_names[i];
			
		}
		setColor(WHITE,BLACK);
		
		if(i<3)
		{
			cout<<"   ";
		}
	}
	cout<<endl;
}	

bool Choose_mode()
{
    cout<<right<<setw(30)<<"START NEW GAME"<<endl;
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
	
// Sets up both players according to the selected game mode and assigns their names and colours.	
void setupPlayers(string names[], int colors[],bool isComputer[], bool vsComputer)
{
	cout<<endl;
	bool taken[4] = { false , false , false , false };
	
	isComputer[0]= false;
	
	// Set up the first human player.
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
    	
    	// Assign the computer a colour that has not already been taken.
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
    	
    	// Set up the second player
        cout<<" Enter name for Player2 (one word): ";  
		cin>>names[1];
		
		while(names[1]==names[0])
		{
			// Keep asking for a name if it is empty or already used.
			setColor(LIGHT_RED , BLACK);
			cout<< " That name is already taken.";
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
			// Check that the selected colour has not already been taken.
			setColor(LIGHT_RED , BLACK);
			cout<< " That colour is already taken.";
			setColor(WHITE,BLACK);
			cout<<" Choose another (1-4): ";
			pick=readChoice(1,4)-1; 		
		}	
		colors[1]=pick;
		taken[pick]=true;				
}
	cout<<endl;
	cout<< " Players ready: ";
	
	// Store the selected player information in the arrays.
	setColor(Color_codes[colors[0]], BLACK);
	cout<<names[0];
	
    setColor(WHITE, BLACK);
    cout<<" vs ";
    
	setColor(Color_codes[colors[1]], BLACK);
	cout<<names[1];  
	
    setColor(WHITE, BLACK);
    cout<<". Press Enter to deal...";

    cin.ignore(1000,'\n');
	cin.get();	  
}

// Displays the current round, player names, total scores and remaining cards.
void showScoreboard(string names[], int colors[], int totals[], int handSize[], int roundNumber, int currentPlayer)
{
	// Display the current round number.
	setColor(WHITE, BLACK);
	cout<<setfill('=')<<setw(51)<<""<<setfill(' ')<<endl;
	cout<<"   502 CARD GAME"<<right<<setw(30)<<"ROUND "<<roundNumber<<endl;
	cout<<setfill('=')<<setw(51)<<""<<setfill(' ')<<endl;
		
	cout<<"    "<<left<<setw(14)<<"Player"<<setw(10)<<"Total"<<"Cards in hand"<<endl;
	
	// Highlight the player whose turn it is.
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
	
	// Display player names using their assigned colours.	
	setColor(Color_codes[colors[i]], BLACK);	
	cout<<left<<setw(14)<<names[i];

    // Display each player's total score and remaining cards.
    setColor(WHITE, BLACK);
	cout<<right<<setw(5)<<totals[i]<<setw(12)<<handSize[i]<<endl;	
	}
	setColor(WHITE, BLACK);
	cout<<setfill('-')<<setw(51)<<""<<setfill(' ')<<endl;		
}
	
const string Suit_names[4]={"Spades","Hearts","Diamonds","Clubs"};

// Prints a card with the specified border colour and indentation.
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

// Displays the top discard card, remaining deck cards and any active card effects.
void showTopCard(int topCard, int deckSize,int pendingDraw, bool pendingSkip, int demandSuit)
{
	// Display the number of cards remaining in the draw pile.
	setColor(WHITE, BLACK);		
	cout<<"Draw pile: "<<deckSize<<" cards";
	
	if(deckSize<10)
      cout<<"         ";
    else
      cout<<"        ";
      
    cout<<"Top card:"<<endl;  
	
	// Display the current top discard card.
    print_indented_card(topCard, BRIGHT_WHITE, 29);
	
	if (pendingDraw > 0 )
	{
		setColor(YELLOW, BLACK);
		
		// Show the pending draw penalty, if any.
		if(pendingDraw==5)
		{	
		    
		    cout<<"  PENALTY: Play an Ace to pass it on, or press 0 to draw 5 cards. "<<endl;
    	}
       	else
    	{
      	    cout<<"  PENALTY: Play a 2 to pass it on, or press 0 to draw "<<pendingDraw<<" cards."<<endl;	
	    }
}
    // Show if the next player must be skipped.
	if(pendingSkip)
	{
	    setColor(YELLOW, BLACK);			
		cout<<"  SKIP: Play an 8 to pass it back, or press 0 to accept the skip."<<endl;
	}

    // Display the demanded suit when a Jack has been played.
	if(demandSuit != NO_DEMAND)
	{
		setColor(YELLOW, BLACK);	
		cout<<"  JACK DEMAND: Play a ";
		
        if(demandSuit == SPADES)
            cout<<"Spade";
        else if(demandSuit == HEARTS)
            cout<<"Heart";
        else if(demandSuit == DIAMONDS)
            cout<<"Diamond";
        else
            cout<<"Club";

        cout<<", a Jack or 7";
        setColor(LIGHT_RED, BLACK);
        printSuit(SEVEN_OF_HEARTS);
        
        setColor(YELLOW, BLACK);
        cout << ", or press 0 to draw." << endl;
	}
	setColor(WHITE,BLACK);	

}

int hand_color(bool can_play)
{
	// Use green for legal cards and grey for illegal cards.
	if(can_play)
	{
		return LIGHT_GREEN;
	}
	return GREY;
}

// Displays the player's hand with card numbers and indicates which cards are legal to play.
void printHand(int hand[], int handSize, bool legal[])
{
	for(int s=0;s<handSize;s+=10)
	{
		// Display cards in rows with a maximum of 10 cards per row.
	    int end;
		end=s+10;
		
		if(end>handSize)
		{
	    	end=handSize;
		} 
	    
	    // Set the card colour according to whether it is legal to play.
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
	     
	    // Use red colour for Hearts and Diamonds.	   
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
       
        // Print card numbers below the cards for player selection.
	    for(int i=s;i<end;i++)
	    {
	    	cout<<"   ["<<i+1<<"]";
	    	
	    	if(i+1<10)
	    	{
	    		cout<<"  ";
			}
			else
			{
				cout<<" ";
			}
		}
		// Move to the next row after displaying 10 cards.
		cout<<endl;	   
    }
} 

// Reads and displays the top 10 players from the highscores file.
void showLeaderboard()
{
   cout<<right;
   cout<<" "<<setfill('=')<<setw(46)<<""<<setfill(' ')<<endl;
   cout<<setw(17)<<"LEADERBOARD"<<"   (lowest total is best)"<<endl;
   cout<<" "<<setfill('=')<<setw(46)<<""<<setfill(' ')<<endl;
   
   cout << "   Rank   " << left << setw(18)<< "Name" << "Score" << endl;
   cout << "   ----   ----------------  -----" << endl;

   // Open the highscores file for reading.
   ifstream file("highscores.txt");
   
   // Handle the case where the file does not exist or contains no scores.
   if (!file)
   {
    cout<<" No scores yet"<<endl;
   }
   else
   {
   	// Read player names and scores from the file.
    string name;
    int score;
    
    int rank=1;
    
    // Display the available records, up to a maximum of 10.
    while (rank<=10 && file>>name && file>>score)
    {
        cout << right << setw(5) << rank << "     " << left << setw(16) << name<< "  " << right << setw(5) << score << endl;  	
    	rank++; 	
    }
    if(rank==1)
    {
   	 cout<<" No scores yet"<<endl;
    }
    file.close();
}
   cout<<"\nPress Enter to return to the main menu...";
   cin.ignore(1000,'\n');
   cin.get();	
}

// Saves a winner's name and score in the highscores file in ascending score order.
void saveWinner( string winnerName, int winnerScore)
{
	string names[11];
	int scores[11];
	
	// Open the existing highscores file and read previous records.
    ifstream file("highscores.txt");
	
	int count=0;
	while( count<10 && file>>names[count] && file>>scores[count])
	{
		count++;
	}
	file.close();
	
	// Add the new winner to the records.
	names[count]=winnerName;
	scores[count]=winnerScore;
	count++;
	
	for(int i=0;i<count-1;i++)
	{
	    for(int j=0;j<count-i-1;j++)
	    {
	    	
	       // Compare adjacent scores and swap them if they are in the wrong order.
		   if(scores[j]>scores[j+1])
	    	{
	    	    // Swap scores
			    int temp=scores[j];
			    scores[j]=scores[j+1];
		    	scores[j+1]=temp;
		    	
		        // Swap corresponding names
			    string tname=names[j];
			    names[j]=names[j+1];
		    	names[j+1]=tname;		    	
		    }
     	}		
	}
	
	ofstream outfile("highscores.txt"); 
	
	if(!outfile)
	{
		cout<<" Error:Unable to save leader board."<<endl;
		return;
	}
	
	if(count>10)
	{
		count=10;
	}
	
	// Write only the top 10 records back to the file.
	for( int i=0;i<count;i++)
	{
        outfile<<names[i]<<" "<<scores[i]<<endl;	
	}
	outfile.close();
}



