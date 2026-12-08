#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <windows.h>
using namespace std;

const int MAX_SETS = 50;

enum BuilderTier
{
	BEGINNER = 1,
	INTERMEDIATE,
	ADVANCED
};

// Struct grouping related LEGO set fields into one record
struct LegoSet
{
	string name;
	int number;
	double price;
};

// Class encapsulating LEGO builder profile state, stats, menu, and report actions
class LegoBuilder
{
private:
	string favoriteTheme;
	int setsOwned;
	double hoursPerWeek;
	double hoursPerYear;
	int totalSetsEntered;
	double totalCollectionValue;
	double averageSetPrice;
	LegoSet sets[MAX_SETS]; // Member array of LegoSet structs

	// Collects and validates a single LegoSet entry
	void collectSetEntry(LegoSet& newSet);
	BuilderTier determineBuilderTier() const;
	void displayTierRecommendation(BuilderTier tier) const;

public:
	LegoBuilder();

	void displayBanner() const;
	void collectInput(char& addAnother);
	void calculateStatistics();
	void displayStatistics() const;
	int displayMenu(char& addAnother);
	void saveReport() const;
	void changeConsoleColor(int colorAttribute) const;
};

int main()
{
	// Declaring the Variables.
	int menuChoice;
	char addAnother = 'N';
	LegoBuilder builder; // Local class instance

	// Call color function to change color
	builder.changeConsoleColor(11);

	// Call upon Welcome Banner Function
	builder.displayBanner();

	// Collect user input & information
	builder.collectInput(addAnother);

	// Calculate the collection statistics
	builder.calculateStatistics();

	// Display the statistics
	builder.displayStatistics();

	// Save and Display the report
	builder.saveReport();

	// Display Menu
	do
	{
		menuChoice = builder.displayMenu(addAnother);
	} while (menuChoice != 4);

	// Restore default console text color before exiting
	builder.changeConsoleColor(7);

	return 0;
}

// Class Member Function Definitions
LegoBuilder::LegoBuilder()
{
	favoriteTheme = "";
	setsOwned = 0;
	hoursPerWeek = 0.0;
	hoursPerYear = 0.0;
	totalSetsEntered = 0;
	totalCollectionValue = 0.0;
	averageSetPrice = 0.0;
}

void LegoBuilder::displayBanner() const
{
	// Display the welcome banner for the LEGO Builder Profile
	cout << "==================================================" << endl;
	cout << "        WELCOME TO THE LEGO BUILDER PROFILE       " << endl;
	cout << "==================================================" << endl;
}

// Collects and validates fields into a single LegoSet struct
void LegoBuilder::collectSetEntry(LegoSet& newSet)
{
	cout << "Enter the name of a LEGO set you own: ";
	getline(cin, newSet.name);

	while (newSet.name.empty())
	{
		cout << "Please enter a non-empty LEGO set name: ";
		getline(cin, newSet.name);
	}

	cout << "Enter the set number for " << newSet.name << ": ";
	cin >> newSet.number;

	// Input validation for LEGO set number (must be greater than 0)
	while (cin.fail() || newSet.number <= 0)
	{
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(200, '\n');
		}

		cout << "Please enter a valid set number greater than 0: ";
		cin >> newSet.number;
	}

	cout << "Enter the price for " << newSet.name << ": $";
	cin >> newSet.price;

	// Input validation for LEGO set price (must be 0 or greater)
	while (cin.fail() || newSet.price < 0.0)
	{
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(200, '\n');
		}

		cout << "Please enter a valid price ($0.00 or more): $";
		cin >> newSet.price;
	}

	cin.ignore(200, '\n');
}

void LegoBuilder::collectInput(char& addAnother)
{
	if (favoriteTheme.empty())
	{
		cout << "What is your favorite LEGO theme or building style? (e.g., Star Wars, City, Custom Creations, etc.)" << endl;
		getline(cin, favoriteTheme);

		// Input validation for favorite LEGO theme
		while (favoriteTheme.empty())
		{
			cout << "Please enter a LEGO theme or building style." << endl;
			getline(cin, favoriteTheme);
		}

		// Prompt the user for the number of LEGO sets they currently own.
		cout << "How many LEGO sets do you currently own?" << endl;
		cin >> setsOwned;

		// Input validation for the number of LEGO sets owned
		while (cin.fail() || setsOwned < 0)
		{
			if (cin.fail())
			{
				cin.clear();
				cin.ignore(200, '\n');
			}

			cout << "Please enter a valid number of LEGO sets (0 or more)." << endl;
			cin >> setsOwned;
		}

		// Prompt the user for the average number of hours they spend building LEGO sets per week.
		cout << "On average, how many hours a week do you spend building LEGO sets?" << endl;
		cin >> hoursPerWeek;

		// Validate input for Hours Per Week
		while (cin.fail() || hoursPerWeek < 0)
		{
			if (cin.fail())
			{
				cin.clear();
				cin.ignore(200, '\n');
			}

			cout << "Please enter a valid number of Hours (0 or more)." << endl;
			cin >> hoursPerWeek;
		}

		// Clear the input buffer before using getline for set entry
		cin.ignore(200, '\n');
	}

	// Loop to allow the user to enter multiple LEGO sets
	do
	{
		if (totalSetsEntered >= MAX_SETS)
		{
			cout << "Maximum session set capacity (" << MAX_SETS << ") reached." << endl;
			break;
		}

		// Local LegoSet instance filled by collectSetEntry and stored in sets[]
		LegoSet currentSet;
		collectSetEntry(currentSet);

		sets[totalSetsEntered] = currentSet;

		totalSetsEntered++;
		totalCollectionValue = totalCollectionValue + currentSet.price;

		// Ask the user if they want to add another LEGO set
		cout << endl;
		cout << "Do you want to add another LEGO set? (Y/N): ";
		cin >> addAnother;
		cin.ignore(200, '\n'); // Clear the input buffer before the next iteration
	} while ((addAnother == 'Y' || addAnother == 'y') && totalSetsEntered < MAX_SETS);
}

void LegoBuilder::calculateStatistics()
{
	// Sum prices directly from the LegoSet array to compute average set price
	double sumFromStructs = 0.0;
	for (int i = 0; i < totalSetsEntered; i++)
	{
		sumFromStructs += sets[i].price;
	}

	if (totalSetsEntered > 0)
	{
		averageSetPrice = sumFromStructs / totalSetsEntered;
	}
	else
	{
		averageSetPrice = 0.0;
	}

	hoursPerYear = hoursPerWeek * 52;
}

void LegoBuilder::displayStatistics() const
{
	cout << endl;
	cout << "====== LEGO COLLECTION STATISTICS ======" << endl;

	for (int statistic = 1; statistic <= 3; statistic++)
	{
		// Display the statistics
		if (statistic == 1)
		{
			cout << "Total Sets Entered: " << totalSetsEntered << endl;
		}
		else if (statistic == 2)
		{
			cout << "Total Collection Value: $" << totalCollectionValue << endl;
		}
		else if (statistic == 3)
		{
			cout << "Average Price Per Set: $" << averageSetPrice << endl;
		}
	}

	// Display the LEGO collection summary.
	cout << endl;
	cout << "========================================" << endl;
	cout << "          COLLECTION SUMMARY" << endl;
	cout << "========================================" << endl;
	cout << "Total Sets Entered: " << totalSetsEntered << endl;
	cout << "Total Collection Value: $" << totalCollectionValue << endl;
	cout << "========================================" << endl;
}

BuilderTier LegoBuilder::determineBuilderTier() const
{
	if (hoursPerWeek >= 8.0 && setsOwned >= 25 && hoursPerYear >= 400.0)
	{
		return ADVANCED;
	}
	else if ((hoursPerWeek >= 5.0 && setsOwned >= 10) || hoursPerYear >= 260.0)
	{
		return INTERMEDIATE;
	}
	else
	{
		return BEGINNER;
	}
}

void LegoBuilder::displayTierRecommendation(BuilderTier tier) const
{
	switch (tier)
	{
	case BEGINNER:
		cout << "Recommended Level: Beginner" << endl;
		if (hoursPerWeek < 3.0 || setsOwned < 5)
		{
			cout << "Recommendation: Aim for 2-3 building hours per week and start with smaller sets." << endl;
		}
		else
		{
			cout << "Recommendation: Maintain a steady weekly building schedule." << endl;
		}
		break;

	case INTERMEDIATE:
		cout << "Recommended Level: Intermediate" << endl;
		cout << "Recommendation: Sort parts by element type and take on larger builds." << endl;
		break;

	case ADVANCED:
		cout << "Recommended Level: Advanced" << endl;
		cout << "Recommendation: Great stage for custom MOCs or modular display layouts." << endl;
		break;

	default:
		cout << "Recommended Level: Beginner" << endl;
		break;
	}
}

int LegoBuilder::displayMenu(char& addAnother)
{
	int menuChoice;
	BuilderTier recommendedTier = determineBuilderTier();

	// Display the user options table
	cout << "==== LEGO Hobby Menu ====" << endl;
	cout << "1. Where to find Your LEGO Hobby Profile" << endl;
	cout << "2. What your building habits are!" << endl;
	cout << "3. Recommend Level & Add Another Set" << endl;
	cout << "4. Thank you for using the LEGO Builder Profile!" << endl;
	cout << "Please enter your choice (1-4): ";
	cin >> menuChoice;

	while (cin.fail())
	{
		cin.clear();
		cin.ignore(200, '\n');
		cout << "Please enter a valid menu number (1-4): ";
		cin >> menuChoice;
	}

	cin.ignore(200, '\n');

	// Switch statement to handle menu choices
	switch (menuChoice)
	{
	case 1:
		cout << "Your LEGO Profile has been saved to report.txt" << endl;
		break;

	case 2:
		if (hoursPerWeek >= 5 && setsOwned >= 10)
		{
			cout << "You are a dedicated LEGO builder!" << endl;
		}
		else
		{
			cout << "You are a casual LEGO builder!" << endl;
		}

		if (hoursPerYear >= 260 && hoursPerWeek >= 5)
		{
			cout << "You spent a lot of time throughout the year building LEGO sets!" << endl;
		}
		else
		{
			cout << "You have plenty of room and time to grow your building time!" << endl;
		}
		break;

	case 3:
		displayTierRecommendation(recommendedTier);
		collectInput(addAnother);
		calculateStatistics();
		saveReport();
		break;

	case 4:
		cout << "Thank you for using the LEGO Builder Profile!" << endl;
		break;

	default:
		cout << "Invalid choice. Please select 1, 2, 3, or 4." << endl;
	}

	return menuChoice;
}

void LegoBuilder::saveReport() const
{
	//Output to a text file
	ofstream reportFile("report.txt");

	// Display the title for the report
	cout << "==================================================" << endl;
	cout << "             MY LEGO HOBBY PROFILE" << endl;
	cout << "==================================================" << endl;

	reportFile << "==================================================" << endl;
	reportFile << "             MY LEGO HOBBY PROFILE" << endl;
	reportFile << "==================================================" << endl;

	// Display Column Headers
	cout << endl;
	cout << left << setw(40) << "Information" << right << setw(15) << "Your Answers" << endl;
	cout << "-------------------------------------------------------" << endl;

	reportFile << endl;
	reportFile << left << setw(40) << "Information" << right << setw(15) << "Your Answers" << endl;
	reportFile << "-------------------------------------------------------" << endl;

	// Format the output to display two decimal places
	cout << fixed << setprecision(2);
	reportFile << fixed << setprecision(2);

	// Display the LEGO Hobby Profile information
	cout << left << setw(40) << "Favorite LEGO Theme/Building Style" << right << setw(15) << favoriteTheme << endl;
	reportFile << left << setw(40) << "Favorite LEGO Theme/Building Style" << right << setw(15) << favoriteTheme << endl;

	cout << left << setw(40) << "Number of LEGO Sets Owned" << right << setw(15) << setsOwned << endl;
	reportFile << left << setw(40) << "Number of LEGO Sets Owned" << right << setw(15) << setsOwned << endl;

	cout << left << setw(40) << "Average Hours Spent Building per Week" << right << setw(15) << hoursPerWeek << endl;
	reportFile << left << setw(40) << "Average Hours Spent Building per Week" << right << setw(15) << hoursPerWeek << endl;

	cout << left << setw(40) << "Total Hours Spent Building per Year" << right << setw(15) << hoursPerYear << endl;
	reportFile << left << setw(40) << "Total Hours Spent Building per Year" << right << setw(15) << hoursPerYear << endl;

	cout << left << setw(40) << "Total LEGO Sets Entered" << right << setw(15) << totalSetsEntered << endl;
	reportFile << left << setw(40) << "Total LEGO Sets Entered" << right << setw(15) << totalSetsEntered << endl;

	cout << left << setw(40) << "Total Collection Value" << right << setw(15) << totalCollectionValue << endl;
	reportFile << left << setw(40) << "Total Collection Value" << right << setw(15) << totalCollectionValue << endl;

	cout << left << setw(40) << "Average Price Per Set" << right << setw(15) << averageSetPrice << endl;
	reportFile << left << setw(40) << "Average Price Per Set" << right << setw(15) << averageSetPrice << endl;

	cout << "-------------------------------------------------------" << endl;
	reportFile << "-------------------------------------------------------" << endl;

	if (totalSetsEntered > 0)
	{
		cout << endl;
		cout << left << setw(25) << "Set Name" << right << setw(12) << "Set #" << setw(18) << "Price" << endl;
		cout << "-------------------------------------------------------" << endl;

		reportFile << endl;
		reportFile << left << setw(25) << "Set Name" << right << setw(12) << "Set #" << setw(18) << "Price" << endl;
		reportFile << "-------------------------------------------------------" << endl;

		// Print each LegoSet record from the struct array
		for (int i = 0; i < totalSetsEntered; i++)
		{
			cout << left << setw(25) << sets[i].name << right << setw(12) << sets[i].number << setw(18) << sets[i].price << endl;
			reportFile << left << setw(25) << sets[i].name << right << setw(12) << sets[i].number << setw(18) << sets[i].price << endl;
		}

		cout << "-------------------------------------------------------" << endl;
		reportFile << "-------------------------------------------------------" << endl;
	}

	// Close the report file
	reportFile.close();
}

void LegoBuilder::changeConsoleColor(int colorAttribute) const
{
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	// Change the console text color
	SetConsoleTextAttribute(hConsole, colorAttribute);
}