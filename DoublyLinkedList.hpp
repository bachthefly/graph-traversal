//==============================================================
// Names: Max Bonsteel, Liam Kaznelson, Bach Nguyen
// Class: CS 271-01
// About: DoublyLinkedList.hpp contains the declarations of
// the DoublyLinkedList class and its methods, as well as the
// implementation of the << friend function to enable printing.
//==============================================================
#include <iostream>
using namespace std;

#ifndef DOUBLYLINKEDLIST_HPP
#define DOUBLYLINKEDLIST_HPP


template <typename T>
class DoublyLinkedList
{
public:
            DoublyLinkedList    ( void );
            DoublyLinkedList    ( const DoublyLinkedList<T> &list );
            ~DoublyLinkedList   ( void );
    void    prepend             ( const T &item );
    void    append              ( const T &item );
    void    insert              ( const T &item, int index );
    void    remove              ( int index );
    void    removeV             (const T  &item);
    int     search              ( const T &item ) const;
    T&      operator[]          ( int index );
    int     length              ( void ) const;
    bool    empty               ( void ) const;
    DoublyLinkedList<T>& operator= (const DoublyLinkedList<T>& list);
    DoublyLinkedList<T> concat  (const DoublyLinkedList<T> &list ) const;
    
    //==============================================================
    // friend ostream& operator<<
    // Overloads the << operator to print the contents of a 
    // DoublyLinkedList object in a comma-separated format. 
    //==============================================================
    friend ostream& operator<<(ostream &os, const DoublyLinkedList<T> &list) {
        Node* current = list.head;
        while (current != nullptr) {
            os << current->item;
            if (current->next != nullptr) {
                os << " ";
            }
            current = current->next;
        }
        return os;
    }

private:
    struct Node
	{
		T		item;
		Node 	*next;
        Node    *prev;
	};
	
	Node	*head;
    Node    *tail;
	int     size;
};

#endif

