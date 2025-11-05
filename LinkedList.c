#include "LinkedList.h"
#include "Defs.h"
#include <stdlib.h>


struct Node_s {
  Element data;
  Node next;
};

struct linkedList_s {
  Node head;
  int length;
  CopyFunction copyfunction;
  FreeFunction freefunction;
  PrintFunction printfunction;
  EqualFunction equalfunction;
};

// Create a new linked list, init an empty list and sets its element-handling function
LinkedList createLinkedList(CopyFunction copy_function, FreeFunction free_function, PrintFunction print_function,EqualFunction equal_function) {
  if(!copy_function || !free_function || !print_function || !equal_function ) { // check if pointer null
    return NULL;
  }
  LinkedList list = malloc(sizeof(struct linkedList_s)); // allocate memory for the struct
  if (!list) { // check if we success
    return NULL;
  }
  // definition
  list -> head = NULL;
  list -> length = 0;
  list -> copyfunction = copy_function;
  list -> freefunction = free_function;
  list -> printfunction = print_function;
  list -> equalfunction = equal_function;
  return list;
}

//Append a new node to the end of the list by using the copy func of the element
Node createNode(LinkedList linked_list,Element element) {
  if(linked_list == NULL|| element == NULL) return NULL;  // check pointer
  Node node = malloc(sizeof(struct Node_s)); //allocated memory
  if(node == NULL) return NULL;  //check if we success
  node->data = linked_list->copyfunction(element); // set the data by the copy func
  if(node->data == NULL) return NULL;
  node->next = NULL;
  return node;
}

// free al the node and their data
status destroyList(LinkedList linkedList) {
  if (!linkedList) {  //check the pointer
    return failure;
  }
  Node current = linkedList->head;
  while (current) {  // delete all the data by moving in loop
    Node temp = current;
    current = current->next ;
    if(temp->data) {

      linkedList->freefunction(temp->data);  // use in freefunc
    }
    free(temp); // free the temp pointer
  }
   free(linkedList);  //free the struct
  return success;
}

//Append a new Node with the given element to the end of the linked list
status appendNode(LinkedList linkedList, Element addNode) {
  if (!linkedList || !addNode) {  //check the pointer
    return failure;
  }

  Node newNode = createNode(linkedList, addNode);  // create a new node in the memory
  if (!newNode) {
    return failure;
  }

  if(!getHead(linkedList)) {  //list is empty
    linkedList->head = newNode;  // set the head
    linkedList->length++;
    return success;
  } else {
    // find last node
    Node curr = linkedList->head;
    while (curr->next) {
      curr = curr->next;
    }
    curr -> next = newNode;
  }
  linkedList -> length++;
  return success;
}

// get the first node
Node getHead(LinkedList linked_list) {
  if (!linked_list) {
    return NULL;
  }
  return linked_list ->head;
}

// return the data of the node
Element getData(Node node) {
  if (!node) {
    return NULL;
  }
  return node->data;
}

// get the next node
Node getNext(Node node) {
  if (!node) {
    return NULL;
  }
  return node->next;
}

// free all the memory in the node and delete from the list
status deleteNode(LinkedList linkedList, Element removeNode) {
  if (!linkedList || !removeNode || !getHead(linkedList) || !(linkedList->equalfunction)) { //check valid
    return failure;
  }

  Node curr = getHead(linkedList);
  Node prev = NULL;

  // search the node
  while (curr && !(linkedList->equalfunction(curr->data, removeNode))) {
    prev = curr;
    curr = getNext(curr);
  }
  // if we cant find him
  if (!curr) {
    return failure;
  }
  // update the pointer
  if (prev) {
    prev->next = curr->next; //
  } else {
    linkedList->head = curr->next; // delete the first node
  }

  // use the free func to realse the data
  if (linkedList->freefunction) {
    linkedList->freefunction(curr->data);
  }
  free(curr); // free the pointer
  linkedList->length--;
  return success;
}


// check if the Node exist
status isNodeInList(LinkedList linkedList, Element element) {
  if (!linkedList || !element) {  // check the pointer
    return failure;
  }
  Node curr = getHead(linkedList);
  while (curr) {
    if(linkedList-> equalfunction(element, curr->data)) {  // compare the data by equal func
      return success;
    }
    curr = getNext(curr);
  }
  return failure;
}

// print the linked list
void displayList(LinkedList linkedList) {
  if(!linkedList) {  //check the pointer
    return;
  }
  Node curr = getHead(linkedList);
  while (curr) {
    linkedList->printfunction(curr->data);  //use the print func
    curr = curr->next;
  }
}

//Get the data of the node in a specified index
Element getDataByIndex(LinkedList linkedList, int index) {
  if (!linkedList || index < 0 || index > linkedList->length) {  //check if valid
    return NULL;
  }
  Node curr = getHead(linkedList);
  for (int i = 0; i < index; i++) { // find the according the index
    curr = getNext(curr);
  }
  return getData(curr);
}

// Give us the length
int getLengthList(LinkedList linkedList) {
  if (!linkedList) {
    return 0;
  }
  return linkedList-> length;
}

// search and return the elemnt from the linked list
Element searchByKeyInList(LinkedList linkedList, Element searchKey) {
  if (!linkedList || !searchKey ) {  //check pointer
    return NULL;
  }
  Node curr = getHead(linkedList);

    while (curr) {
    if (linkedList->equalfunction(curr->data,searchKey)) {
      return curr->data;
    }
    curr = getNext(curr);
  }
  return NULL;
}



