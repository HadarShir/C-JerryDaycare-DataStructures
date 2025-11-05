#ifndef LinkedList_h
#define LinkedList_h
#include "Defs.h"

// Typedef for the Linkedlist struct
typedef struct linkedList_s* LinkedList;

// Typedef for the Node struct
typedef struct  Node_s* Node;

//return the first node in the list
Node getHead(LinkedList linkedList);

// return the next node in the linked list
Node getNext(Node node);

// return the data of the node
Element getData(Node node);

//Create a new linked list with the provided element function
LinkedList createLinkedList(CopyFunction copy_function, FreeFunction free_function, PrintFunction print_function,EqualFunction equal_function);

// free function to linked list, free all the allocated memory
status destroyList(LinkedList linkedList);

//Create a new Node with the provided element function
Node createNode(LinkedList linked_list,Element element) ;

//Append a new Node with the given element to the end of the linked list
status appendNode(LinkedList linkedList, Element addNode);

// free function to linked list, free all the allocated memory
status deleteNode(LinkedList linkedList, Element removeNode);

//Check if Node exist
status isNodeInList(LinkedList linkedList, Element element);

//Print func for linked list
void displayList(LinkedList linkedList);

//Get the data of the node in a specified index
Element getDataByIndex(LinkedList linkedList, int index);

// Get the lenght of the linked list
int getLengthList(LinkedList linkedList);

//search element in the list and return him
Element searchByKeyInList(LinkedList linkedList, Element searchKey);




#endif