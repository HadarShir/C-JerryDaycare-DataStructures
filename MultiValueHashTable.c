#include "MultiValueHashTable.h"
#include "HashTable.h"
#include "KeyValuePair.h"
#include "LinkedList.h"

struct MultiValueHashTable_s {
  hashTable hash_table;
  int hashNumber;
  CopyFunction copyValue;
  FreeFunction freeValue;
  PrintFunction printValue;
  PrintFunction printKey;
  EqualFunction equalValue;
  TransformIntoNumberFunction transformIntoNumber;
};

//copy linked list for element
Element copylinkedlist_war(Element element) {
  if (element == NULL) {
    return NULL;
  }
  LinkedList copy = (LinkedList) element;
  return copy;
}

//free linked list for elemnt
status destroyLinkedlist_war(Element element) {
  if (element == NULL) {
    return failure;
  }
  return destroyList((LinkedList)element);
}
// print func for elemnt
status displayLinkedlist_war(Element element) {
  if (element == NULL) {
    return failure;
  }
  displayList((LinkedList)element);
  return success;
}

//Create a multi hash
MultiValueHashTable createMultiValueHashTable(CopyFunction copyKey, FreeFunction freeKey,
  PrintFunction printKey, CopyFunction copyValue, FreeFunction freeValue,EqualFunction equalValue, EqualFunction equalKey,
  PrintFunction printValue, TransformIntoNumberFunction transformIntoNumber, int hashNumber){

  if( copyKey == NULL || freeKey == NULL || printKey == NULL || copyValue == NULL || equalKey == NULL|| freeValue == NULL ||equalValue == NULL ||printValue == NULL|| transformIntoNumber == NULL) {
    return NULL;  // check all the pointer
  }
  if(hashNumber < 0) return NULL; // check valid size
  MultiValueHashTable multi_hash_table = malloc(sizeof(struct MultiValueHashTable_s));  // aloocate memory for the struct
  if (multi_hash_table == NULL)  return NULL; // if the alloc failed


  multi_hash_table->hash_table = createHashTable(copyKey,freeKey,printKey,copylinkedlist_war,destroyLinkedlist_war, displayLinkedlist_war,equalKey,transformIntoNumber,hashNumber
    );  // create hash
  if (multi_hash_table->hash_table == NULL) {
    return NULL;
  }

  multi_hash_table->hashNumber = hashNumber;
  multi_hash_table->copyValue = copyValue;
  multi_hash_table->freeValue = freeValue;
  multi_hash_table->printValue = printValue;
  multi_hash_table->printKey = printKey;
  multi_hash_table->equalValue = equalValue;
  multi_hash_table->transformIntoNumber = transformIntoNumber;
  return multi_hash_table;

}

// free all the memory we allocated in create multi
status destroyMultiValueHashTable(MultiValueHashTable multiValueHashTable) {
  if(multiValueHashTable == NULL) { // check the pointer
    return failure;
  }
  if (multiValueHashTable->hash_table) { // free the hash
    if (destroyHashTable((multiValueHashTable->hash_table)) == failure) return failure;
  }
  multiValueHashTable->hash_table = NULL; // free the pointer
  free(multiValueHashTable); // free the struct
  return success;
}



// add to multi val by key
status addToMultiValueHashTable(MultiValueHashTable multiValueHashTable, Element key, Element value) {
  if(multiValueHashTable == NULL|| key == NULL || value == NULL) {  // check the pointer
    return failure;
  }
  LinkedList temp =(LinkedList) lookupInMultiValueHashTable(multiValueHashTable, key);  // if already exsit
  if(!temp) { // the key not exist
    LinkedList temp1 = createLinkedList(multiValueHashTable->copyValue,multiValueHashTable->freeValue,multiValueHashTable->printValue,multiValueHashTable->equalValue);
    if(temp1 == NULL) {  // failed to create the list
      return failure;
    }
    appendNode(temp1,value) ; // add the value to the struct by adding the node to the linked list
    addToHashTable(multiValueHashTable->hash_table,(Element)key,(Element)temp1) ;

    return success;
  } else // the key exist
    return appendNode(temp,value); ;
}


// return linked list accordint the key if exist
LinkedList lookupInMultiValueHashTable(MultiValueHashTable multiValueHashTable, Element key) {
  if(multiValueHashTable == NULL|| key == NULL) { // check the pointer
    return NULL;
  }
  LinkedList templist = (LinkedList)lookupInHashTable(multiValueHashTable->hash_table, key); // check if the key exist in hash
  if(templist != NULL) {
    return templist; // we found the list
  }
  else {
    return NULL;
  }
}

// remove element from the struct
status removeFromMultiValueHashTable(MultiValueHashTable multiValueHashTable, Element key, Element value) {
  if(multiValueHashTable == NULL|| key == NULL || value == NULL) {  // check the pointer
    return failure;
  }
  // search the key
  LinkedList templist = (LinkedList)lookupInMultiValueHashTable(multiValueHashTable, key);
  if(templist == NULL) {
    return failure;  // we cant find the item
  }
  else { // we found the list that contain the key
    Element toremove = (Element) searchByKeyInList(templist, value);  // of search in the list the val
    if(toremove == NULL) {  /// we cant find
      return failure;
    }
    else { // we found the elem
      if (deleteNode(templist,value) == failure) {
        return failure;
      }
      if(getLengthList(templist) == 0) { // we removed the last item in the list
        removeFromHashTable(multiValueHashTable->hash_table, key);
      }
      return success;
    }
  }
}

// print func
status displayMultiValueHashTable(MultiValueHashTable multiValueHashTable, Element key) {
  if(multiValueHashTable == NULL) { // check the pointer
    return failure;
  }
  LinkedList templist = (LinkedList)lookupInHashTable(multiValueHashTable->hash_table, key); // serach the val by key
  if(templist == NULL) {
    return failure;
  } else {
  displayList(templist); // use the print func of list
  }
  return success;
}
