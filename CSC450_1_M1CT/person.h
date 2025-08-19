/*
 * person.h
 *
 *  Created on: Aug 16, 2025
 *      Author: Nastacio
 */

#ifndef PERSON_H_
#define PERSON_H_
#include <string>

using namespace std;

class person
{
	// Person class represents a person within the program - contains personally identifiable information.
private:
	static const int num_fields = 6; // Static variable containing the number of fields contained within the class.
	unsigned int     id;

	string first_name;
	string last_name;
	string street_address;
	string city;
	string state;
	unsigned int zip;

public:
	person()
	{// Public Default Constructor.
		this->id = 0;
		this->first_name = "";
		this->last_name = "";
		this->street_address = "";
		this->city = "";
		this->state = "";
		this->zip = -1;
	}

	person(string first_name, string last_name, string street_address, string city, string state, unsigned int zip)
	{// Public Constructor allowing field parameters to be set at object declaration.
		this->id = 0;
		this->first_name = first_name;
		this->last_name = last_name;
		this->street_address = street_address;
		this->city = city;
		this->state = state;
		this->zip = zip;
	}

	~person()
	{// De-constructor to clean up memory.
		this->first_name.clear();
		this->last_name.clear();
		this->street_address.clear();
		this->city.clear();
		this->state.clear();
	}

	unsigned int ID() const
	{// Returns th user id.
		return (this->id);
	}

	void ID(unsigned int id)
	{// Sets the user id.
		this->id = id;
	}

	string FirstName()
	{// Returns the first name field.
		return (this->first_name);
	}

	void FirstName(string first_name)
	{// Sets the first name field.
		this->first_name = first_name;
	}

	string LastName()
	{// Returns the last name field.
		return (this->last_name);
	}

	void LastName(string last_name)
	{// Sets the last name field.
		this->last_name = last_name;
	}

	string StreetAddress()
	{// Returns the street address field.
		return (this->street_address);
	}

	void StreetAddress(string street_address)
	{// Sets the street name field.
		this->street_address = street_address;
	}

	string City()
	{// Returns the city name field.
		return (this->city);
	}

	void City(string city)
	{// Sets the city name field.
		this->city = city;
	}

	string State()
	{// Returns the state field.
		return (this->state);
	}

	void State(string state)
	{// Sets the state field.
		this->state = state;
	}

	unsigned int Zip() const
	{// Returns the zip field.
		return (this->zip);
	}

	void Zip(unsigned int zip)
	{// Sets the zip field.
		this->zip = zip;
	}
};


#endif /* PERSON_H_ */


















































