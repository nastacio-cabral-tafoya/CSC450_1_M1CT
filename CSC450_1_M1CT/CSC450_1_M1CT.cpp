//============================================================================
// Name        : M1CT_CSC450_1.cpp
// Author      : Nastacio M Cabral - Tafoya
// Version     : 1.0
// Copyright   : No copyright.
// Description : Stores information for a fictional person.
//============================================================================

#include <iostream>
#include <cstdlib>
#include "person.h"
#include "PersonDataStorage.h"
#include "MyFunctions.h"

using namespace std;
using namespace MyFunctions; // My functions.

PersonDataStorage database; // Global Declaration for data storage object.

// Function prototypes.
void display_data();
void display_record(person* record);
bool ExitLoop(string prompt);
bool AddPerson();
bool RemovePerson();
bool EditPerson();

int main()
{// Main function.
	bool   exit = false; // Terminates main program loop if true.
	string user_input = "";    // User input.
	string msg = "";    // Error messages.

	//PersonDataStorage * database = new PersonDataStorage();

	while (!exit)
	{// Loops continuously until the user selects option 4, then responds with a yes.
		system("cls");
		display_data(); // Displays database data to the user.

		if (msg.length() > 0)
		{// Displays message to the user if the string is not empty.
			cout << "<MESSAGE>" << msg << endl;
			msg = "";
		}

		// User is prompted to select an option.
		cout << "Select an option from the list:\n"
			"\t1. Add Person\n"
			"\t2. Edit Person\n"
			"\t3. Remove Person\n"
			"\t4. Exit\n"
			"Option > ";

		getline(std::cin, user_input); // Retrieves user input and stores in the string.

		if (user_input == "1")
		{// User selected the "Add Person" Option.
			if (AddPerson())
			{// New Person was added successfully.
				msg = "<SUCCESS>: New person was added successfully!";
			}
			else
			{// New Person was not added.
				msg = "<ERROR>: New person could not be added!";
			}
		}
		else if (user_input == "2")
		{// User selected the "Edit Person" Option.
			if (EditPerson())
			{// The person record was successfully edited.
				msg = "<SUCCESS>: Person data was edited successfully!";
			}
			else
			{// The person record data could not be edited.
				msg = "<ERROR>: Person data could not be edited!";
			}
		}
		else if (user_input == "3")
		{// User selected the "Remove Person" Option.
			if (RemovePerson())
			{// The person record was successfully removed from the database.
				msg = "<SUCCESS>: New person was removed successfully!";
			}
			else
			{// The person record was not successfully removed from the database.
				msg = "<ERROR>: New person could not be removed!";
			}
		}
		else if (user_input == "4")
		{// User specified they wanted to exit the main menu.
			exit = ExitLoop("Are you sure you want to exit the program?");
		}
		else
		{// User entered an invalid response.
			msg = "<ERROR>: \"" + user_input + "\" is not a valid entry!";
		}

		user_input = "";
	}

	return 0; // Program terminates.
}

void display_data()
{// Displays the database data as a table with neatly aligned columns.
	string       field_names[] = { "ID", "First Name", "Last Name", "Street Address", "City", "State", "ZIP" };
	unsigned int max_lengths[] = { 2, 10, 9, 14, 4, 5, 3 };

	for (unsigned int i = 0; (i < database.length); i++)
	{// Loops trough the max_lengths array.
		person* record = database.get(i);
		string   field_data[] = { to_string(record->ID()), record->FirstName(), record->LastName(), record->StreetAddress(), record->City(), record->State(), to_string(record->Zip()) };

		for (unsigned int j = 0; (j < (sizeof(max_lengths) / sizeof(max_lengths[0]))); j++)
		{// If the record at the current field has a larger length than the previous maximum, the max length value is updated.
			if (field_data[j].length() > max_lengths[j])
			{
				max_lengths[j] = field_data[j].length();
			}
		}


	}

	for (unsigned int i = 0; (i < (sizeof(max_lengths) / sizeof(max_lengths[0]))); i++)
	{// Displays the field names / title row for each field.
		if (i > 0)
		{
			cout << " | ";
		}

		cout << MakeLength(max_lengths[i], field_names[i], ' ');
	}

	cout << endl;

	for (unsigned int i = 0; (i < database.length); i++)
	{// Iterates through each record in the database.
		person* record = database.get(i);
		string   field_data[] = { to_string(record->ID()), record->FirstName(), record->LastName(), record->StreetAddress(), record->City(), record->State(), to_string(record->Zip()) };

		for (unsigned int j = 0; (j < (sizeof(max_lengths) / sizeof(max_lengths[0]))); j++)
		{// Prints each field of the record one at a time. I chose to loop because it reduced the amount of characters necessary to code the printing of each record as opposed to using one long cout line.
			if (j > 0)
			{
				cout << " | ";
			}

			cout << MakeLength(max_lengths[j], field_data[j], ' ');
		}

		cout << endl;
	}

	cout << endl;
}

void display_record(person* record)
{// Displays the data in a single record.
	cout <<
		"ID ...........: " << record->ID() <<
		"\nFirst Name....: " << record->FirstName() <<
		"\nLast Name ....: " << record->LastName() <<
		"\nStreet Address: " << record->StreetAddress() <<
		"\nCity .........: " << record->City() <<
		"\nState ........: " << record->State() <<
		"\nZIP Code .....: " << record->Zip() <<
		endl << endl;
}

bool ExitLoop(string prompt)
{// Prompts the user to ask if they are sure they want to exit the menu they are in.
	bool   exit = false;
	string user_input = "";
	string msg = "";

	do
	{// Runs at least once.
		system("cls");
		if (msg.length() > 0)
		{// Displays Error message (if any) to the user.
			cout << "ERROR: " << msg << endl;
			msg = "";
		}

		cout << prompt << " (y/n): ";
		getline(std::cin, user_input);

		if ((ToUpperCase(user_input) == "Y") || (ToUpperCase(user_input) == "YES"))
		{// User responded with a yes, they will exit the menu they are in.
			msg = "";
			exit = true;
		}
		else if ((ToUpperCase(user_input) == "N") || (ToUpperCase(user_input) == "NO"))
		{// User responded with a no, they will remain in the menu they are in. Current prompt will exit because the msg string is blank.
			msg = "";
		}
		else
		{// User entered an invalid response, error message is set and will be displayed at the start of the next iteration.
			msg = "<ERROR>: \"" + user_input + "\" is not a valid entry!";
		}

		user_input = "";
	} while (msg.length() > 0);

	return (exit);
}

bool AddPerson()
{// Adds person record to the database.
	string user_input = "";
	string msg = "";
	person newPerson;

	system("cls");

	// User is prompted for input.
	cout << "Please enter the following information (\"exit\" to quit):" << endl;
	cout << "\tFirst Name (\"exit\" to quit): ";
	getline(std::cin, user_input);

	if (ToUpperCase(user_input) == "EXIT")
	{// Exits menu, person record is not saved.
		return (false);
	}

	newPerson.FirstName(user_input); // Stores specified first name in record.

	cout << "\tLast Name: ";
	getline(std::cin, user_input);

	if (ToUpperCase(user_input) == "EXIT")
	{// Exits menu, person record is not saved.
		return (false);
	}

	newPerson.LastName(user_input); // Stores specified last name in record.

	cout << "\tStreet Address: ";
	getline(std::cin, user_input);

	if (ToUpperCase(user_input) == "EXIT")
	{// Exits menu, person record is not saved.
		return (false);
	}

	newPerson.StreetAddress(user_input); // Stores specified street address in record.

	cout << "\tCity: ";
	getline(std::cin, user_input);

	if (ToUpperCase(user_input) == "EXIT")
	{// Exits menu, person record is not saved.
		return (false);
	}

	newPerson.City(user_input); // Stores specified city name in record.

	cout << "\tState: ";
	getline(std::cin, user_input);

	if (ToUpperCase(user_input) == "EXIT")
	{// Exits menu, person record is not saved.
		return (false);
	}

	newPerson.State(user_input); // Stores specified state name in record.

	do
	{
		if (msg.length() > 0)
		{// Displays error message (if any) to the user.
			cout << "ERROR: " << msg << endl << endl;
			msg = "";
		}

		cout << "\tZip Code: ";
		getline(std::cin, user_input);

		if (ToUpperCase(user_input) == "EXIT")
		{// Exits menu, person record is not saved.
			return (false);
		}

		if (isint_str(user_input) && (user_input.length() == 5))
		{// If the user's input is a valid zip code, the specified zip code is stored in the record.
			newPerson.Zip(strToInt(user_input));
		}
		else
		{// User did not enter a valid zip code. User is re-prompted, and error messaged is displayed at the start of the next iteration.
			msg = "\"" + user_input + "\" is not a valid zip code!";
		}
	} while (msg.length() > 0);

	newPerson.ID(database.getKey()); // Sets the database key / id for the new record.

	database.insert(newPerson); // Inserts the new record in the database.

	return (true); // New person record successfully created and stored to the database.
}

bool RemovePerson()
{// Removes the specified record from the database.
	string user_input = "";

	system("cls");
	display_data(); // Displays database data to the user.

	cout << "Enter the ID of the person you wish to remove (\"exit\" to quit): ";
	getline(std::cin, user_input);

	if (ToUpperCase(user_input) == "EXIT")
	{// User cancelled the removal of the person record.
		return (false);
	}

	return (database.remove(strToInt(user_input))); // If the record was successfully removed, a true value is returned, if the person record was not removed successfully (such as not existing), a false value is returned.
}

bool EditPerson()
{// Allows the user to edit / change the data stored in the person record.
	bool     exit = false;   // If true the menu loop will break, if false, the menu loop will continue until the user chooses to exit.
	string   user_input = "";      // User Input holder. (string type allows for error checking)
	string   msg = "";      // Displays error information to the user.
	person* record = nullptr;

	system("cls");
	display_data(); // Database data is displayed to the user.

	// User is prompted to select the record they would like to edit by entering the record id.
	cout << "Enter the ID of the person you wish to edit (\"exit\" to quit): ";
	getline(std::cin, user_input);

	if (ToUpperCase(user_input) == "EXIT")
	{// User exited the prompt, will return to main menu.
		return (false);
	}

	record = database.retrieve(strToInt(user_input)); // Specified record is retrieved, if the record does not exist, a nullptr value will be returned.

	while (!exit && (record != nullptr))
	{// Loops until the user exits, but only if the specified record could be found in the database.
		system("cls");
		display_record(record); // Database data is displayed to the user.

		if (msg.length() > 0)
		{// Displays error message (if any) to the user.
			cout << "ERROR: " << msg << endl << endl;
			msg = "";
		}

		// User is prompted to select the field they would like to make changes to.
		cout << "Which field would you like to edit?\n"
			"\t1. First Name\n"
			"\t2. Last Name\n"
			"\t3. Street Address\n"
			"\t4. City\n"
			"\t5. State\n"
			"\t6. Zip Code\n"
			"\t7. Exit\n"
			"Option > ";
		getline(std::cin, user_input);

		if (user_input == "1")
		{// User selected the "First Name" field.
			system("cls");
			display_record(record); // Database data is displayed to the user.

			cout << "\tFirst Name (\"exit\" to quit): ";
			getline(std::cin, user_input);

			if (ToUpperCase(user_input) != "EXIT")
			{// New first name data is updated in the selected record.
				record->FirstName(user_input);
			}
		}
		else if (user_input == "2")
		{// User selected the "Last Name" field.
			system("cls");
			display_record(record); // Database data is displayed to the user.

			cout << "\tLast Name (\"exit\" to quit): ";
			getline(std::cin, user_input);

			if (ToUpperCase(user_input) != "EXIT")
			{// New last name data is updated in the selected record.
				record->LastName(user_input);
			}
		}
		else if (user_input == "3")
		{
			system("cls");
			display_record(record); // Database data is displayed to the user.

			cout << "\tStreet Address (\"exit\" to quit): ";
			getline(std::cin, user_input);

			if (ToUpperCase(user_input) != "EXIT")
			{// New street address data is updated in the selected record.
				record->StreetAddress(user_input);
			}
		}
		else if (user_input == "4")
		{
			system("cls");
			display_record(record); // Database data is displayed to the user.

			cout << "\tCity (\"exit\" to quit): ";
			getline(std::cin, user_input);

			if (ToUpperCase(user_input) != "EXIT")
			{// New city name data is updated in the selected record.
				record->City(user_input);
			}
		}
		else if (user_input == "5")
		{
			system("cls");
			display_record(record); // Database data is displayed to the user.

			cout << "\tState (\"exit\" to quit): ";
			getline(std::cin, user_input);

			if (ToUpperCase(user_input) != "EXIT")
			{// New state name data is updated in the selected record.
				record->State(user_input);
			}
		}
		else if (user_input == "6")
		{
			system("cls");
			display_record(record); // Database data is displayed to the user.

			do
			{
				if (msg.length() > 0)
				{// Displays error message (if any) to the user.
					cout << "ERROR: " << msg << endl << endl;
					msg = "";
				}

				cout << "\tZip Code (\"exit\" to quit): ";
				getline(std::cin, user_input);

				if (ToUpperCase(user_input) == "EXIT")
				{// User cancelled zip code editing.
					return (false);
				}

				if (isint_str(user_input) && (user_input.length() == 5))
				{// If the user's input for the zip code is a valid zip code, it is updated in the record.
					record->Zip(strToInt(user_input));
				}
				else
				{// User did not enter a valid zip code, user will be reprompted after the error message is displayed in the next iteration.
					msg = "\"" + user_input + "\" is not a valid zip code!";
				}
			} while (msg.length() > 0);
		}
		else if (user_input == "7")
		{// User chose to exit the record edit menu. User will return to the main menu.
			exit = ExitLoop("Are you sure you want to exit the record editor?");
		}
		else
		{// User did not enter a valid response. Error message is set and will be displayed to the user in the next iteration.
			msg = "<ERROR>: \"" + user_input + "\" is not a valid entry!";
		}
	}

	return (exit); // Returns true if the record was successfully edited, returns false if not.
}

















































