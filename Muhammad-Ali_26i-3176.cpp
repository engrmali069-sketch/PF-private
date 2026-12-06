// 502 CARD GAME - STUDENT 2 PART (screens, input, files)
// Functions: readChoice, showInstructions, setupPlayers, showScoreboard,
//            showTopCard, printHand, showLeaderboard, saveWinner

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <windows.h>

using namespace std;

// ==========================================
//            GLOBAL CONSTANTS
// ==========================================
const int PLAYERS = 2;
const int DECK_SIZE = 52;
const int START_CARDS = 7;
const int MAX_HAND = 52;
const int LIMIT = 502;
const int MAX_SCORES = 10;

const int SPADES = 0, HEARTS = 1, DIAMONDS = 2, CLUBS = 3;
const int ACE = 0, TWO = 1, SEVEN = 6, EIGHT = 7, JACK = 10;
const int ACE_OF_SPADES = 0, SEVEN_OF_HEARTS = 19;
const int NO_DEMAND = -1;
const int DRAW = 0;

const int BLACK = 0, WHITE = 7, GREY = 8, LIGHT_GREEN = 10, LIGHT_RED = 12;
const int BLUE = 9, CYAN = 11, MAGENTA = 13, YELLOW = 14, BRIGHT_WHITE = 15;

// ==========================================
//                COMMON FUNCTIONS
// ==========================================
void setColor(int text_color, int bg_color)
{
    HANDLE console_handle = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(console_handle, (bg_color * 16) + text_color);
}

void clearScreen()
{
    system("cls");
}

int getSuit(int card)
{
    return card / 13;
}

int getValue(int card)
{
    return card % 13;
}

// ==========================================
//             HELPER FUNCTIONS 
// ==========================================

void waitForEnter()
{
    cout<<"\nPress Enter to continue...";
    cin.ignore(1000, '\n');
}

string intToString(int number)
{
    if(number == 0)
    {
        return "0";
    }
    string result_str = "";
    bool is_negative = false;
    if(number < 0)
    {
        is_negative = true;
        number = -number;
    }
    while(number > 0)
    {
        char digit = '0' + (number % 10);
        result_str = digit + result_str;
        number = number / 10;
    }
    if(is_negative)
    {
        result_str = "-" + result_str;
    }
    return result_str;
}

string getSuitSymbol(int suit)
{
    if(suit == SPADES)
    {
        return "\xE2\x99\xA0";
    }
    if(suit == HEARTS)
    {
        return "\xE2\x99\xA5";
    }
    if(suit == DIAMONDS)
    {
        return "\xE2\x99\xA6";
    }
    return "\xE2\x99\xA3";
}

string getSuitName(int suit)
{
    if(suit == SPADES)
    {
        return "Spades";
    }
    if(suit == HEARTS)
    {
        return "Hearts";
    }
    if(suit == DIAMONDS)
    {
        return "Diamonds";
    }
    return "Clubs";
}

string getValueText(int value)
{
    if(value == ACE)
    {
        return "A";
    }
    if(value == JACK)
    {
        return "J";
    }
    if(value == 11)
    {
        return "Q";
    }
    if(value == 12)
    {
        return "K";
    }
    return intToString(value + 1);
}

int getSymbolColor(int suit, int normal_color)
{
    if(suit == HEARTS || suit == DIAMONDS)
    {
        return LIGHT_RED;
    }
    return normal_color;
}

int getColorFromChoice(int choice)
{
    if(choice == 1)
    {
        return BLUE;
    }
    if(choice == 2)
    {
        return CYAN;
    }
    if(choice == 3)
    {
        return MAGENTA;
    }
    return YELLOW;
}

string getColorName(int color)
{
    if(color == BLUE)
    {
        return "Blue";
    }
    if(color == CYAN)
    {
        return "Cyan";
    }
    if(color == MAGENTA)
    {
        return "Magenta";
    }
    return "Yellow";
}

string toLowerText(string text)
{
    for(int i = 0; i < (int)text.length(); i++)
    {
        text[i] = tolower(text[i]);
    }
    return text;
}

void printPadded(string text, int width)
{
    cout<<text;
    for(int i = (int)text.length(); i < width; i++)
    {
        cout<<" ";
    }
}

void printCardRow(int card, int row, int border_color)
{
    int suit = getSuit(card);
    string val_text = getValueText(getValue(card));
    int gap = 5 - (int)val_text.length();

    setColor(border_color, BLACK);
    if(row == 0 || row == 4)
    {
        cout<<"+-----+";
    }
    else if(row == 1)
    {
        cout<<"|"<<val_text;
        for(int i = 0; i < gap; i++)
        {
            cout<<" ";
        }
        cout<<"|";
    }
    else if(row == 2)
    {
        cout<<"|  ";
        setColor(getSymbolColor(suit, border_color), BLACK);
        cout<<getSuitSymbol(suit);
        setColor(border_color, BLACK);
        cout<<"  |";
    }
    else
    {
        cout<<"|";
        for(int i = 0; i < gap; i++)
        {
            cout<<" ";
        }
        cout<<val_text<<"|";
    }
    setColor(WHITE, BLACK);
}

// ==========================================
// STUDENT 2 FUNCTIONS IMPLEMENTATION
// ==========================================

// 1. readChoice
int readChoice(int low, int high)
{
    int choice;
    while(true)
    {
        if(cin>>choice)
        {
            if(choice >= low && choice <= high)
            {
                cin.ignore(1000, '\n');
                return choice;
            }
        }
        else
        {
            cin.clear();
            string discard_input;
            cin>>discard_input;
        }
        setColor(LIGHT_RED, BLACK);
        cout<<"Invalid input! Please enter a number from "<<low<<" to "<<high<<": ";
        setColor(WHITE, BLACK);
    }
}

// 2. showInstructions
void showInstructions()
{
    clearScreen();
    setColor(YELLOW, BLACK);
    cout<<"==============================================\n";
    cout<<"               502 - INSTRUCTIONS             \n";
    cout<<"==============================================\n\n";
    setColor(WHITE, BLACK);

    cout<<"GOAL\n";
    cout<<"  Two players try to get rid of all their cards in every round.\n";
    cout<<"  When one player finishes, the cards left in the other player's\n";
    cout<<"  hand become penalty points. A player whose total reaches "<<LIMIT<<"\n";
    cout<<"  or more LOSES the game. A lower total is a better score.\n\n";

    cout<<"SETUP\n";
    cout<<"  One 52-card deck is used. Each player gets "<<START_CARDS<<" cards in every round.\n";
    cout<<"  The top card of the deck starts the discard pile.\n\n";

    cout<<"YOUR TURN\n";
    cout<<"  Play ONE card that matches the top card by suit or by value,\n";
    cout<<"  or enter 0 to draw one card (drawing ends your turn, and the\n";
    cout<<"  drawn card cannot be played in the same turn).\n";
    cout<<"  Green cards can be played, grey cards cannot.\n\n";

    cout<<"SPECIAL CARDS\n";
    cout<<"  2             Next player draws 2 cards. They can play another 2 to\n";
    cout<<"                pass it on (+2 each time) or enter 0 to draw them all.\n";
    cout<<"  Ace of Spades Next player draws 5 cards. They can play any other Ace to\n";
    cout<<"                pass the 5 cards on, or enter 0 to draw 5.\n";
    cout<<"  8             Next player is skipped. They can play an 8 to pass the\n";
    cout<<"                skip back, or enter 0 to accept it. (With 2 players an\n";
    cout<<"                8 means you play again.)\n";
    cout<<"  Jack          Can be played on any card. You choose a suit; the next\n";
    cout<<"                player must play that suit, a Jack or the 7 of Hearts.\n";
    cout<<"  7 of Hearts   You win the round at once, even with cards left. It cannot\n";
    cout<<"                be played while a penalty or skip is waiting.\n";
    cout<<"  A waiting penalty or skip must be answered first.\n\n";

    cout<<"PENALTY POINTS (cards left in the loser's hand)\n";
    cout<<"  7 of Hearts, Ace of Spades ........ 100\n";
    cout<<"  Any 2, any 8, any Jack ............  30\n";
    cout<<"  Other Aces ........................  20\n";
    cout<<"  Any 10, Queen or King .............  10\n";
    cout<<"  Any 3, 4, 5, 6, 9 and a 7 that is not a heart ... 5\n";
    cout<<"  The round winner adds 0 points.\n\n";

    cout<<"LEADERBOARD\n";
    cout<<"  If a human player wins, the final total is saved in highscores.txt.\n";
    cout<<"  Only the 10 best (lowest) scores are kept.\n";

    waitForEnter();
}

// Helper for single word name input
string readPlayerName(string prompt, string existing_name, string default_name)
{
    string entered_name;
    while(true)
    {
        cout<<prompt;
        if(!(cin>>entered_name))
        {
            cin.clear();
            string junk;
            cin>>junk;
            return default_name;
        }

        cin.ignore(1000, '\n');

        if(entered_name.length() > 15)
        {
            cout<<"Name is too long (maximum 15 letters). Try again.\n";
            continue;
        }

        if(existing_name != "" && toLowerText(entered_name) == toLowerText(existing_name))
        {
            cout<<"That name is already taken. Enter a different name: ";
            continue;
        }

        return entered_name;
    }
}

void showColorMenu(int taken_color)
{
    for(int i = 1; i <= 4; i++)
    {
        int color = getColorFromChoice(i);
        cout<<"  "<<i<<". ";
        setColor(color, BLACK);
        cout<<getColorName(color);
        setColor(WHITE, BLACK);
        if(color == taken_color)
        {
            cout<<" (taken)";
        }
        cout<<"\n";
    }
}

// 3. setupPlayers
void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer)
{
    clearScreen();
    setColor(YELLOW, BLACK);
    cout<<"========== PLAYER SETUP ==========\n\n";
    setColor(WHITE, BLACK);

    isComputer[0] = false;
    isComputer[1] = vsComputer;

    if(vsComputer)
    {
        names[0] = readPlayerName("Enter your name (one word): ", "Computer", "Player1");
        names[1] = "Computer";
    }
    else
    {
        names[0] = readPlayerName("Enter name for Player 1 (one word): ", "", "Player1");
        names[1] = readPlayerName("Enter name for Player 2 (one word): ", names[0], "Player2");
    }

    // Player 1 color selection
    cout<<"\nChoose a colour for "<<names[0]<<":\n";
    showColorMenu(-1);
    cout<<"Enter your choice (1-4): ";
    int pick1 = readChoice(1, 4);
    colors[0] = getColorFromChoice(pick1);

    // Player 2 color selection
    if(vsComputer)
    {
        for(int i = 1; i <= 4; i++)
        {
            int check_color = getColorFromChoice(i);
            if(check_color != colors[0])
            {
                colors[1] = check_color;
                break;
            }
        }
        cout<<"\nComputer gets the colour ";
        setColor(colors[1], BLACK);
        cout<<getColorName(colors[1]);
        setColor(WHITE, BLACK);
        cout<<".\n";
    }
    else
    {
        cout<<"\nChoose a colour for "<<names[1]<<":\n";
        showColorMenu(colors[0]);
        cout<<"Enter your choice (1-4): ";
        while(true)
        {
            int pick2 = readChoice(1, 4);
            int selected_color = getColorFromChoice(pick2);
            if(selected_color == colors[0])
            {
                setColor(LIGHT_RED, BLACK);
                cout<<"That colour is already taken. Choose another (1-4): ";
                setColor(WHITE, BLACK);
            }
            else
            {
                colors[1] = selected_color;
                break;
            }
        }
    }

    cout<<"\nPlayers ready: "<<names[0]<<" vs "<<names[1]<<". Press Enter to deal...";
    waitForEnter();
}

// 4. showScoreboard
void showScoreboard(string names[], int colors[], int totals[], int handSize[], int roundNumber, int currentPlayer)
{
    setColor(YELLOW, BLACK);
    cout<<"==================================================\n";
    cout<<"  ROUND "<<roundNumber<<"\n";
    cout<<"==================================================\n";
    setColor(WHITE, BLACK);

    for(int i = 0; i < PLAYERS; i++)
    {
        if(i == currentPlayer)
        {
            cout<<" -> ";
        }
        else
        {
            cout<<"    ";
        }

        setColor(colors[i], BLACK);
        printPadded(names[i], 16);
        setColor(WHITE, BLACK);

        cout<<"Total: ";
        printPadded(intToString(totals[i]), 6);
        cout<<"Cards: "<<handSize[i]<<"\n";
    }
    cout<<"--------------------------------------------------\n";
}

// 5. showTopCard
void showTopCard(int topCard, int deckSize, int pendingDraw, bool pendingSkip, int demandSuit)
{
    cout<<"Draw pile: "<<deckSize<<" card";
    if(deckSize != 1)
    {
        cout<<"s";
    }
    cout<<"\n";

    cout<<"Top card:\n";
    for(int row = 0; row < 5; row++)
    {
        cout<<"  ";
        printCardRow(topCard, row, BRIGHT_WHITE);
        cout<<"\n";
    }

    if(pendingDraw > 0)
    {
        setColor(LIGHT_RED, BLACK);
        cout<<"PENALTY: you must draw "<<pendingDraw<<" cards!\n";
        setColor(WHITE, BLACK);
        if(getValue(topCard) == ACE)
        {
            cout<<"  Play an Ace to pass it on, or enter 0 to draw.\n";
        }
        else
        {
            cout<<"  Play a 2 to pass it on, or enter 0 to draw.\n";
        }
    }
    else if(pendingSkip)
    {
        setColor(LIGHT_RED, BLACK);
        cout<<"SKIP: you are skipped!\n";
        setColor(WHITE, BLACK);
        cout<<"  Play an 8 to pass the skip back, or enter 0 to accept it.\n";
    }
    else if(demandSuit != NO_DEMAND)
    {
        setColor(LIGHT_GREEN, BLACK);
        cout<<"JACK DEMAND: play a ";
        setColor(getSymbolColor(demandSuit, LIGHT_GREEN), BLACK);
        cout<<getSuitSymbol(demandSuit)<<" "<<getSuitName(demandSuit);
        setColor(LIGHT_GREEN, BLACK);
        cout<<" card, a Jack or the 7 of Hearts.\n";
        setColor(WHITE, BLACK);
    }
    cout<<"\n";
}

// 6. printHand
void printHand(int hand[], int handSize, bool legal[])
{
    const int PER_ROW = 10;

    for(int start = 0; start < handSize; start += PER_ROW)
    {
        int end = start + PER_ROW;
        if(end > handSize)
        {
            end = handSize;
        }

        // Card labels [1], [2], etc.
        for(int i = start; i < end; i++)
        {
            string label = "[" + intToString(i + 1) + "]";
            int space = 7 - (int)label.length();
            int left = space / 2;
            int right = space - left;

            for(int s = 0; s < left; s++)
            {
                cout<<" ";
            }
            setColor(BRIGHT_WHITE, BLACK);
            cout<<label;
            setColor(WHITE, BLACK);
            for(int s = 0; s < right; s++)
            {
                cout<<" ";
            }
            cout<<" ";
        }
        cout<<"\n";

        // Card row drawing
        for(int row = 0; row < 5; row++)
        {
            for(int i = start; i < end; i++)
            {
                int card_color = GREY;
                if(legal[i])
                {
                    card_color = LIGHT_GREEN;
                }

                printCardRow(hand[i], row, card_color);
                cout<<" ";
            }
            cout<<"\n";
        }
        cout<<"\n";
    }
}

// 7. showLeaderboard
void showLeaderboard()
{
    clearScreen();
    setColor(YELLOW, BLACK);
    cout<<"==============================================\n";
    cout<<"           LEADERBOARD  (TOP "<<MAX_SCORES<<")\n";
    cout<<"==============================================\n\n";
    setColor(WHITE, BLACK);

    string names[MAX_SCORES];
    int scores[MAX_SCORES];
    int score_count = 0;

    ifstream leaderboard_file("highscores.txt");
    if(leaderboard_file.is_open())
    {
        while(score_count < MAX_SCORES && leaderboard_file>>names[score_count]>>scores[score_count])
        {
            score_count++;
        }
        leaderboard_file.close();
    }

    if(score_count == 0)
    {
        cout<<"No scores yet. Win a game to be the first on the leaderboard!\n";
    }
    else
    {
        cout<<"  Rank   Name              Score\n";
        cout<<"  ----------------------------------\n";
        for(int i = 0; i < score_count; i++)
        {
            cout<<"  ";
            printPadded(intToString(i + 1), 7);
            printPadded(names[i], 18);
            cout<<scores[i]<<"\n";
        }
        cout<<"\n  (A lower score is better)\n";
    }

    waitForEnter();
}

// 8. saveWinner
void saveWinner(string winnerName, int winnerScore)
{
    string player_names[MAX_SCORES + 1];
    int player_scores[MAX_SCORES + 1];
    int record_count = 0;

    ifstream in_file("highscores.txt");
    if(in_file.is_open())
    {
        while(record_count < MAX_SCORES && in_file>>player_names[record_count]>>player_scores[record_count])
        {
            record_count++;
        }
        in_file.close();
    }

    player_names[record_count] = winnerName;
    player_scores[record_count] = winnerScore;
    record_count++;

    // Standard bubble sort
    for(int pass = 0; pass < record_count - 1; pass++)
    {
        for(int i = 0; i < record_count - 1 - pass; i++)
        {
            if(player_scores[i] > player_scores[i + 1])
            {
                int temp_score = player_scores[i];
                player_scores[i] = player_scores[i + 1];
                player_scores[i + 1] = temp_score;

                string temp_name = player_names[i];
                player_names[i] = player_names[i + 1];
                player_names[i + 1] = temp_name;
            }
        }
    }

    if(record_count > MAX_SCORES)
    {
        record_count = MAX_SCORES;
    }

    ofstream out_file("highscores.txt");
    if(out_file.is_open())
    {
        for(int i = 0; i < record_count; i++)
        {
            out_file<<player_names[i]<<" "<<player_scores[i]<<"\n";
        }
        out_file.close();
    }
}

// ==========================================
// MAIN MENU (4 options matching the manual)
// ==========================================
int main()
{
    SetConsoleOutputCP(65001);

    int choice = 0;
    while(choice != 4)
    {
        clearScreen();
        cout<<"----------------------------------------------------\n";
        cout<<"               WELCOME TO 502 CARD GAME             \n";
        cout<<"----------------------------------------------------\n\n";
        cout<<"                     MAIN MENU                      \n";
        cout<<"----------------------------------------------------\n";
        cout<<"1. Start New Game\n";
        cout<<"2. Instructions\n";
        cout<<"3. View Leaderboard\n";
        cout<<"4. Exit\n";
        cout<<"----------------------------------------------------\n";
        cout<<"Enter your choice (1-4): ";

        choice = readChoice(1, 4);

        if(choice == 1)
        {
            string player_names[PLAYERS];
            int player_colors[PLAYERS];
            bool is_computer[PLAYERS];

            cout<<"\nSTART NEW GAME\n";
            cout<<"1. Vs Player (2 people share this computer)\n";
            cout<<"2. Vs Computer (you against the computer)\n";
            cout<<"Enter your choice (1-2): ";
            int mode = readChoice(1, 2);

            setupPlayers(player_names, player_colors, is_computer, mode == 2);

            int totals[PLAYERS] = {0, 0};
            int hand_size[PLAYERS] = {7, 7};
            int sample_hand[7] = {0, 19, 36, 47, 1, 2, 3};
            bool sample_legal[7] = {true, false, true, true, false, false, true};

            clearScreen();
            showScoreboard(player_names, player_colors, totals, hand_size, 1, 0);
            showTopCard(19, 37, 0, false, NO_DEMAND);
            printHand(sample_hand, 7, sample_legal);
            waitForEnter();
        }
        else if(choice == 2)
        {
            showInstructions();
        }
        else if(choice == 3)
        {
            showLeaderboard();
        }
    }

    return 0;
}
