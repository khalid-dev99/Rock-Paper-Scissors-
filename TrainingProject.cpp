#include<iostream>
#include<ctime>
#include<cstdlib>

using namespace std;

enum enChoice {

	Stone = 1, Paper = 2, Scissors = 3

};

enum enWinner {

	Player1 = 1, Computer = 2, Draw = 3

};

struct stRound {

	int round = 0;
	enChoice playerChoice;
	enChoice compterChoice;
	enWinner winner;
	string winnerName;
};

struct stFinal {

	int round = 0;
	int playerwinTimes = 0;
	int ComWinTimes = 0;
	int drawTimes = 0;
	enWinner winner;
	string winnerName = "";
};

int random(int From, int To) {

	int randnum = rand() % (To - From + 1) + From;
	return randnum;
}

int EnterNumRounds() {

	int num = 0;
	do {
	
		cout << "Enter the number of Rounds [1-10]: ";
		cin >> num;

	} while (num > 10 || num < 1);
	return num;
}

string ChoiceName(enChoice choice) {

	string ArrChoices[3] = { "Stone", "Paper", "Sisscors" };
	return ArrChoices[choice - 1];
}

string WinnerName(enWinner winner) {

	string arrWinner[3] = { "Player1", "Computer", "Draw"};
	return arrWinner[winner - 1];
}

enChoice playerCh() {

	int choice;
	do {
		cout << endl;
		cout << "Your Choice: [1]:Stone , [2]:Paper , [3]:Sicssors : ";
		cin >> choice;

	} while (choice < 1 || choice > 3);
	return enChoice(choice);
}

enChoice computerCh()
{

	return (enChoice)random(1, 3);

}

enWinner whoWin(stRound round) 
{
	if (round.playerChoice == round.compterChoice)
	{
		return enWinner::Draw;
	}

	switch (round.playerChoice)
	{
	case enChoice::Scissors:
		if (round.compterChoice == enChoice::Stone) {
			return enWinner::Computer;
		}
		break;

	case enChoice::Paper:
		if (round.compterChoice == enChoice::Scissors)
		{
			return enWinner::Computer;
		}
		break;

	case enChoice::Stone:
		if (round.compterChoice == enChoice::Paper)
		{
			return enWinner::Computer;
		}
		break;
	}

	return enWinner::Player1;
}

void setColor(enWinner winner)
{

	switch (winner) {

	case enWinner::Computer:
		system("color 4F");
		cout << "\a";
		break;

	case enWinner::Player1:
		system("color 2F");
		break;

	case enWinner::Draw:
		system("color 6F");
		break;
	}

}



void PrintResults(stRound round)
{
	cout << endl;

	cout << "____________Round [" << round.round << "]____________" << endl;
	cout << "Player Choice: " << ChoiceName(round.playerChoice) << endl;
	cout << "Computer Choice: " << ChoiceName(round.compterChoice) << endl;
	cout << "Winner: " << round.winnerName << endl;
	cout << "----------------------------------------\n";
	cout << endl;
	
	setColor(round.winner);
}

enWinner WhoWinTheGame(int Computer, int Player) {

	if (Computer > Player)
		return enWinner::Computer;
	else if (Player > Computer)
		return enWinner::Player1;
	else
		return enWinner::Draw;
}

stFinal FillGameResults(int round, int playerwinTimes, int ComWinTimes, int drawTimes) {

	stFinal results;

	results.round = round;
	results.playerwinTimes = playerwinTimes;
	results.ComWinTimes = ComWinTimes;
	results.drawTimes = drawTimes;
	results.winner = WhoWinTheGame(ComWinTimes, playerwinTimes);
	results.winnerName = WinnerName(results.winner);
	
	return results;
}

stFinal PlayGame(int HowManyRounds) 
{
	stRound RoundDetails;

	int ComputerWins = 0, PlayerWins = 0, Draw = 0;
	
	for(int i = 1; i <= HowManyRounds; i++)
	{
		cout << endl;
		cout << "Rounds [" << i << "] begins: " << endl;
		RoundDetails.round = i;
		RoundDetails.compterChoice = computerCh();
		RoundDetails.playerChoice = playerCh();
		RoundDetails.winner = whoWin(RoundDetails);
		RoundDetails.winnerName = WinnerName(RoundDetails.winner);

		if (RoundDetails.winner == enWinner::Player1)
			PlayerWins++;
		else if (RoundDetails.winner == enWinner::Computer)
			ComputerWins++;
		else
			Draw++;

		PrintResults(RoundDetails);
	}
	return FillGameResults(HowManyRounds,PlayerWins ,ComputerWins, Draw);
}

string Tabs(int numberOftabs) 
{
	string t = "";

	for (int i = 1; i < numberOftabs; i++) {

		t += "\t";
		cout << t;
	}

	return t;
}

void showOverScreen()
{
	cout << Tabs(2) << "---------------------------------------------------------" << endl;
	cout << Tabs(2) << "          +++ G   A   M   E   O  V  E  R +++\n";
	cout << Tabs(2) << "---------------------------------------------------------" << endl;
}


void showFinalResults(stFinal screen) 
{
	cout << Tabs(2) << "____________________[Game Results]__________________________\n";
	cout << Tabs(2) << "       Game rounds   :" << screen.round << endl;
	cout << Tabs(2) << "       Computer wins :" << screen.ComWinTimes << endl;
	cout << Tabs(2) << "       Players wins  :" << screen.playerwinTimes << endl;
	cout << Tabs(2) << "       Draw times    :" << screen.drawTimes << endl;
	cout << Tabs(2) << "       Game winner   :" << screen.winnerName << endl;
	cout << Tabs(2) << "------------------------------------------------------------\n";

	
}

void ResetScreen() {

	system("cls");
	system("color 0F");
}

void StartGame()
{

	char yes = 'Y';
	do
	{
		ResetScreen();
		stFinal results = PlayGame(EnterNumRounds());
		showOverScreen();
		showFinalResults(results);
	
		cout << endl << Tabs(3) << "Do you want to play again? (Y/N): ";
		cin >> yes;

	} while (yes == 'y' || yes == 'Y');


}

int main()
{

	srand((unsigned)time(NULL));

	StartGame();

	return 0;
}