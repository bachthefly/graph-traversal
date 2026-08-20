//==============================================================
// Names: Max Bonsteel, Liam Kaznelson, Bach Nguyen
// Class: CS 271-01
// About: DoublyLinkedList.cpp contains the implementations of
// the methods for the DoublyLinkedList class, as defined in
// the header file DoublyLinkedList.hpp.
//==============================================================

#include <iostream>
#include <stdlib.h>
#include "DoublyLinkedList.hpp"
#include <stdexcept>
using namespace std;

//==============================================================
// default constructor
// Set the the size to 0
// Set the head pointer to nullptr
// Set the tail pointer to nullptr
// PARAMETERS:
// none
// RETURN VALUE:
// none. but create a new linked list
//==============================================================
template <typename T>
    DoublyLinkedList<T>::DoublyLinkedList    ( void )
{
    size = 0;
    head = nullptr;
    tail = nullptr;
}

//==============================================================
// copy constructor
// creates a new doubly linked list that is a deep copy 
// of the passed-in list by copying elements 
// PARAMETERS: list
// RETURN VALUE: none
//==============================================================
template <typename T>
    DoublyLinkedList<T>::DoublyLinkedList    ( const DoublyLinkedList<T> &list )
{
    size = 0;
    head = nullptr;
    tail = nullptr;

    Node *current = list.head;
    while(current != nullptr){
        this->append(current->item);
        current = current->next;
    }
}


//========================================================
// destructor
// deletes DoublyLinkedList object, and all elements in list to
// ensure memory leakage does not happen
// parameters: none
// return value: none
//========================================================
template <typename T>
   DoublyLinkedList<T>::~DoublyLinkedList(void)
{
   Node * ptr = head;
   while( head != NULL)   
   {
       ptr = head->next; // assigns ptr the second list element
       delete head;   //delete first element in list
       head = ptr;    //assign head to the next element
   }
   // make head and tail null to avoid dangling pointers
   head = NULL;
   tail = NULL;
   size = 0;
}


//==============================================================
// prepend
// This method appends a new item onto the start of the 
// doubly linked list
// PARAMETERS:
// -item: a new item of type T to append
// RETURN VALUE
// -none, but changes the list by adding a new item 
// at the start.
//==============================================================
template <typename T>
    void DoublyLinkedList<T>::prepend             ( const T &item )
{
    //Assigning value to new node
    Node *qtr = new Node;
    qtr -> item = item;
    qtr -> prev = nullptr;
    qtr -> next = head;
    
    if(head == nullptr)
    {
        head = tail = qtr;
    }
    else
    {
        head->prev = qtr;
        head = qtr;
    }
    size++;
}

//==============================================================
// append
// This method appends a new item onto the end of the 
// doubly linked list
// PARAMETERS:
// -item: a new item of type T to append
// RETURN VALUE
// -none, but changes the list by adding a new item 
// at the end.
//==============================================================
template <typename T>
    void DoublyLinkedList<T>::append              ( const T &item )
{
    //Assigning value to new node
    Node *qtr = new Node;
    qtr -> item = item;
    qtr -> next = nullptr;
    qtr -> prev = tail;
    
    if(tail == nullptr)
    {
        head = tail = qtr;
    }
    else
    {
        tail->next = qtr;
        tail = qtr;
    }
    size++;
}

//==============================================================
// insert
// This method insert a new item onto the end of the 
// doubly linked list at the index
// PARAMETERS:
// -item: a new item of type T to append
// -index: the index we wish to insert item
// RETURN VALUE
// -none, but changes the list by inserting a new item 
// to the desired index.
//==============================================================
template <typename T>
    void DoublyLinkedList<T>::insert              ( const T &item, int index )
{
    if (index < 0 || index >= size) 
    {  
        throw out_of_range("Index is out of bounds");
    }
    if(index == 0)
    {
        prepend(item);
        return;
    }
    if(index == size)
    {
        append(item);
        return;
    }
    Node *qtr = new Node;
    qtr -> item = item;
    qtr -> next = nullptr;
    qtr -> prev = nullptr;

    Node *current = head;
    //Moving to the node before insertion index
    for(int i = 0;i < index - 1;i++){
        current = current-> next;
    }

    // Adjust pointers to insert the new node in the list
    qtr->next = current->next;
    qtr->prev = current;
    current->next->prev = qtr;
    current->next = qtr;
    size++;
    return;
}

//==============================================================
// remove
// removes the item at the position specified by the index and exception for invalid indexes
// PARAMETERS: the index
// RETURN VALUE: none
//==============================================================
template <typename T> 
void DoublyLinkedList<T>:: remove              ( int index)
{
    if (index < 0 || index >= size) {
		throw std::out_of_range("Index out of range"); // Exception for invalid index
	}

	Node * current = head;

	// Removing the head node
	if (index == 0) {
		head = head->next;
		if (head != nullptr) {
			head->prev = nullptr;
		}
		delete current;
		size--;
		return;
}
	// Traverse to the node to remove
	for (int i = 0; i < index; ++i) {
		current = current->next;
	}

	// Removing the node
	current->prev->next = current->next;
	if (current->next != nullptr) {
		current->next->prev = current->prev;
	} else { // if removing the tail node
		tail = current->prev;
	}
	delete current; // Free the memory
	size--;
}

//==============================================================
// removeV
// removes the item with the specified value
// PARAMETERS: the index
// RETURN VALUE: none
//==============================================================
template <typename T> 
void DoublyLinkedList<T>:: removeV              (const T &item)
{
    int ind = this->search(item);
    if (ind == -1) { //if val not in list 
		return;
	}
    this->remove(ind);

}




//==============================================================
// search
// Searches the list for the first element with the same
// value as input item, and returns index of that element.
// PARAMETER: "item" - constant reference to the value to be
// searched for.
// Return Value: integer index of first element with the same
// value as item, or -1 if item not in list.
//==============================================================
template <typename T>
int DoublyLinkedList<T>::search              ( const T &item ) const
{
   int index = 0;
   Node * ptr = head; //gets pointer to track
  
   while(index < size-1 && ptr->item != item)
   {
       index ++;
       ptr = ptr->next;
  
   }
  
   if(ptr->item == item)
   { return index;}
   else return -1;
  
}

//==============================================================
// operator[]
// The indexing operator [] returns a reference to the item
// at the Lists specified index.
// PARAMETERS: "index" - integer index value of element to be referenced
// RETURN VALUE: reference to object of datatype T
//==============================================================
template <typename T>
T & DoublyLinkedList<T>::operator[]          ( int index )
{
  
   if(index < 0 || index > (size-1)) // generate runtime error and exit
   {
       throw out_of_range("Index is out of bounds");
      
   }
   else
   {
       Node * ptr;
       ptr = new Node(*head); //assign new pointer which will iterate thru list
       int ind = 0;           //index integer
       while(ind < index)
       {
           ind++;
           ptr = ptr->next;
          
       }
      
       T & ret = ptr->item; //reference to item to be returned
       return ret;
      
   }
}


//==============================================================
// length
// returns the number of elements in the DoublyLinkedList.
// PARAMETERS: None
// RETURN VALUE: integer size of the list.
//==============================================================
template <typename T>
int DoublyLinkedList<T>::length              ( void ) const
{
   return size;
}

//==============================================================
// empty
// checks if the list is empty by verifying the size of the list
// PARAMETERS: none
// RETURN VALUE: corresponding boolean
//==============================================================
template <typename T> 
bool DoublyLinkedList<T>::    empty               ( void ) const
{
	return size == 0;
}


//==============================================================
// concatenation
// this operator concatenates two list. It creates a new doubly linked list and appends 
// 2 lists into new list
// PARAMETERS:
// list: a doubly linked list
// Return values:
// A list that is a concatenation from 2 lists.
//==============================================================
template <typename T>    
    DoublyLinkedList<T> DoublyLinkedList<T>::concat  (const DoublyLinkedList<T> &list ) const
{
    DoublyLinkedList<T> result;

    Node* current = this->head;
    while (current != nullptr) {
        result.append(current->item); 
        current = current->next;
    }
    current = list.head;
    while (current != nullptr) {
        result.append(current->item); 
        current = current->next;
    }

    return result;
}


//==============================================================
// Assignment Operator
// This method assigns one doubly linked list to another by
// performing a deep copy. 
// PARAMETERS:
// - list: A constant reference to another DoublyLinkedList<T> object
// RETURN VALUE:
// - A reference to the current DoublyLinkedList<T> object
//==============================================================
template <typename T>
DoublyLinkedList<T>& DoublyLinkedList<T>::operator=(const DoublyLinkedList<T>& list) {
    // Check for self-assignment
    if (this == &list) {
        return *this;
    }

    // Clear the current list to avoid memory leaks
    this->~DoublyLinkedList();

    // Initialize new copy from the given list
    Node* current = list.head;
    while (current != nullptr) {
        this->append(current->item);
        current = current->next;
    }

    return *this;
}