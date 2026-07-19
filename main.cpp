#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <fstream>
#include <vector>

using namespace std;

void check(string guess);
bool checkDuplicates(string guess);

string answer;

int main()
{
	vector<string> words;
	ifstream file("words.txt");
	if (!file)
	{
		cout << "Error opening file";
		return 1;
	}
	string word;
	while (file >> word)
		words.push_back(word);
	
	//Get random word
	srand(time(nullptr));
	int size = words.size();
	answer = words[rand() % size];
	
//	cout << answer <<endl;
	
	cout << "-----------------------------------------------------------" << endl;
	cout << "                          WORDLE                           " << endl;
	cout << "-----------------------------------------------------------" << endl;
	
	for (int i = 1; i <= 6; i++)
	{
		string guess;
		do
		{
			cout << "Enter Guess " << i << ": ";
			getline(cin, guess);
			//Convert input to all lowercase
			for (int i=0; i < 5; i++)
				guess[i] = tolower(guess[i]);
			//Check for winning input
			if (guess == answer)
			{
				cout << "\n\n\t\t\tYou win! The word was: " << answer << endl;
				return 0;
			}

			if (guess.length() == 5 && !checkDuplicates(guess))
			{
				cout << "\n";
				check(guess);
				cout << "\n";
			}
			
			if (guess.length() != 5)
				cout << "\t\t\tPlease enter a 5-letter word.\n";
			
			if (checkDuplicates(guess))
				cout << "\t\t\tYou cannot use a letter more than twice!\n";
		}
		while (guess.length() != 5 || checkDuplicates(guess));
	
	}
	
	cout << "You couldn't guess '" << answer << "' in 6 tries. LOSER!" << endl;
	
	return 0;
}

void check(string guess)
{
	for (int i=0; i < 5; i++)
	{
		cout << "\t| " << static_cast<char>(toupper(guess[i])) << " |";
	}
	cout << "\n";
	cout << "\t--------------------------------------" << "\n";
	for (int i=0; i < 5; i++)
	{
		if (guess[i] == answer[i])
			cout << "\t| G |";
		else if (answer.find(guess[i]) != string::npos)
			cout << "\t| Y |";
		else
			cout << "\t| X |";
	}		

	cout << "\n";
}

bool checkDuplicates(string guess)
{	
	for (int i=0; i < 5; i++)
	{
		int count = 0;
		for (int j=0; j < 5; j++)
		{
			if (guess[i] == guess[j])
				count++;
		}
		if (count > 2)
			return true;
	}
	return false;
}
