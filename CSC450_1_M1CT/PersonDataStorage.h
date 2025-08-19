/*
 * PersonDataStorage.h
 *
 *  Created on: Aug 16, 2025
 *      Author: nastacio
 */

#ifndef PERSONDATASTORAGE_H_
#define PERSONDATASTORAGE_H_
#include <string>
#include "person.h"

using namespace std;

class PersonDataStorage
{// Class for Person Data Storage - Linked List - Object
private:
	struct node
	{// Linked List Node
		person data;
		node* link;
	};

	node* first; // Start of linked list.
	node* last;  // End of linked list.

public:
	unsigned int length; // Number of nodes in the linked list.
	unsigned int key;    // The next available record key for assignment to a new record in the linked list.

	PersonDataStorage()
	{// Public default constructor.
		this->first = nullptr;
		this->last = nullptr;
		this->length = 0;
		this->key = (10000 + length);
	}

	unsigned int getKey()
	{// Returns the key value.
		return (this->key);
	}

	person* retrieve(unsigned int id)
	{// Returns a pointer to the person object with the id specified.
		node* current = this->first;

		while (current != nullptr)
		{// Iterates through the linked list until it finds a record with the specified id.
			if (current->data.ID() == id)
			{
				break;
			}

			current = current->link;
		}

		return (&current->data);
	}

	person* get(unsigned int index)
	{// Returns the person object stored in the linked list at the specified index.
		node* current = this->first;

		for (unsigned int i = 0; (i < index); i++)
		{// Returns a pointer to the person object at the specified index within the linked list.
			current = current->link;
		}

		return (&current->data);
	}

	void insert(person info)
	{// Adds a new person to the linked list. - Appends to the end.
		node* newNode = new node;
		newNode->data = info;
		newNode->link = nullptr;

		if (this->first == nullptr)
		{// If the list is empty, the first and last pointers are set up, data is inserted at the front of the list.
			this->first = newNode;
			this->last = this->first;
		}
		else
		{// If the linked list is not empty, the data is added to the end of the list.
			this->last->link = newNode;
			this->last = this->last->link;
		}

		// List size is incremented by one.
		this->length++;
		this->key++;
	}

	bool remove(unsigned int id)
	{// Removes a node from the list at the specified index.
		if (this->first == nullptr)
		{// If the index specified is out of bounds, or the list is empty - the function returns to prevent further execution. I'm too lazy to implement exception handling at this time.
			return (false);
		}

		node* current = this->first;

		if (this->first->data.ID() == id)
		{// If the node specified for removal is the first node in the list, the first pointer is moved to the next node in the list and the node at the specified index is destroyed.
			cout << "MADE IT!!!" << endl;

			this->first = this->first->link;
			delete current;

			if (this->first == nullptr)
			{// If the first pointer is now nullptr, the linked list is empty, ensures the last pointer is equal to the first pointer.
				this->last = this->first;
			}

			// List size is decremented by one.
			this->length--;
		}
		else
		{// The node specified for removal is not the first node in the list.
			node* rmNode = nullptr;

			while (current->link != nullptr)
			{// Iterates through the linked list until the next node from current in the linked list has the specified id.
				if (current->link->data.ID() == id)
				{
					break;
				}
				else
				{
					current = current->link;
				}
			}

			if (current->link == nullptr)
			{
				return (false);
			}

			// Points to the next node from current, links the current node to the node after the next. Destroys the selected node.
			rmNode = current->link;
			current->link = current->link->link;
			delete rmNode;

			if (current->link == nullptr)
			{// If the pointer to the next node is null, then the current node is the last node in the list, last is set equal to current.
				this->last = current;
			}

			// List size is decremented by one.
			this->length--;
		}

		return (true);
	}
};

#endif /* PERSONDATASTORAGE_H_ */

















































