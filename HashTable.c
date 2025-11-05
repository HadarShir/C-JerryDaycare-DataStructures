#include "HashTable.h"
#include "LinkedList.h"
#include "KeyValuePair.h"


// casting from element to KVP type
Element KVPcopy(Element element) {
    if(!element) {
        return NULL;
    }
    KeyValuePair Pair = (KeyValuePair) element;
    return Pair;
}

// casting to free func
status KVPfree(Element element) {
    if(!element) {
        return failure;
    }
    KeyValuePair Pair = (KeyValuePair) element;
    return destroyKeyValuePair(Pair);
}

//casting to print func
status KVPprint(Element element) {
    if(!element) {
        return failure;
    }
    KeyValuePair Pair = (KeyValuePair) element;
    displaypair(Pair);
    return success;
}

// casting to equalfunc
bool KVPequals(Element a, Element b) {
    if(!a || !b) {
        return false;
    }
    return isEqualKey( a,b);
}

struct hashTable_s {
    LinkedList*  cells ;
    int hashNumber ;
    CopyFunction copyKey;
    FreeFunction freeKey;
    PrintFunction printKey;
    CopyFunction copyValue;
    FreeFunction freeValue;
    PrintFunction printValue;
    EqualFunction equalKey;
    TransformIntoNumberFunction transformIntoNumber;

};


// create a new hash table
hashTable createHashTable(CopyFunction copyKey, FreeFunction freeKey, PrintFunction printKey, CopyFunction copyValue,
    FreeFunction freeValue, PrintFunction printValue, EqualFunction equalKey,
    TransformIntoNumberFunction transformIntoNumber, int hashNumber) {
    if (!copyKey || !freeKey || !printKey || !copyValue || !freeValue || !printValue || !equalKey || !transformIntoNumber) {
        return NULL; // check all the pointer
    }
    if (hashNumber < 1) return NULL;  // check valid size

    hashTable hashtable = malloc(sizeof(struct hashTable_s));  // allocates memory for the struct
    if (!hashtable) {  // check if we success
        return NULL;
    }
    hashtable->cells =(LinkedList*) malloc(hashNumber * sizeof(LinkedList));  // aloocat memory for linked list
    if (hashtable->cells == NULL) {  // check if success
      destroyHashTable(hashtable); // if we failed we need to free the memory of the hash struct
      return NULL;
    }
    for (int i = 0; i < hashNumber; i++) {
        // for each cell we need to create a linked list with the right func - KVP
        hashtable ->cells[i] = createLinkedList(KVPcopy, KVPfree, KVPprint, KVPequals );
        if ( hashtable->cells[i] == NULL ) {
            destroyHashTable(hashtable); // if we faild in the way we must free the memory
            return NULL;
        }
    }
    hashtable->transformIntoNumber = transformIntoNumber;
    hashtable->copyKey = copyKey;
    hashtable-> copyValue = copyValue;
    hashtable->freeKey = freeKey;
    hashtable->freeValue = freeValue;
    hashtable->printKey = printKey;
    hashtable->printValue = printValue;
    hashtable->equalKey = equalKey;
    hashtable->hashNumber = hashNumber ;
    return hashtable;

}

// free all the memory in the struct
status destroyHashTable(hashTable hashtable) {
    if(!hashtable) { // check the pointer
        return failure;
    }
    for (int i = 0; i < hashtable->hashNumber; i++) {
        LinkedList cell = hashtable->cells[i]; // each cell contain linked list
        if ( cell != NULL) {
            destroyList(cell);
        }
    }
    free(hashtable->cells);
    free(hashtable);
    return success;
}

// add KVP to hash
status addToHashTable(hashTable hash_table, Element key,Element value) {
    if(!hash_table || !key || !value) { // check the pointer
        return failure;
    }
    if (lookupInHashTable(hash_table,key)) return failure;  // already in the hash
    int index = hash_table->transformIntoNumber(key) % hash_table->hashNumber;  // find the place in hash table

    KeyValuePair kvp = createKeyValuePair(key, value, hash_table->copyKey, hash_table->copyValue,hash_table->freeKey,hash_table->freeValue
        ,hash_table->printKey, hash_table->printValue, hash_table->equalKey);  // crete the struct
    if(!kvp) {  // check if we success
        return failure;
    }
    status status1 = appendNode(hash_table->cells[index], kvp) ;  // append the elemnt
    if (status1 == failure) {
        destroyKeyValuePair(kvp) ; // if we failed we must to free al the memory
        return failure;
    }
    kvp = NULL;
    return status1;
}

// search and return the element in hash
Element lookupInHashTable(hashTable hash_table, Element key) {
    if(hash_table == NULL|| key == NULL) {  //check the pointer
        return NULL;
    }
    int index = hash_table->transformIntoNumber(key) % hash_table->hashNumber;  // find the place
    KeyValuePair kvp = searchByKeyInList(hash_table->cells[index], key); // in the right place we have the linked list
    if (kvp == NULL) {  // we cant find the element
        return NULL;
    }
    return getValue(kvp) ;  // return the data

}

// remove elent from hash
status removeFromHashTable(hashTable hash_table, Element key) {
    if (hash_table == NULL  || key == NULL ) {  // check the pointer
        return failure;
    }

    int index = hash_table->transformIntoNumber(key) % hash_table->hashNumber;  // find the right place
    if (hash_table->cells[index] == NULL) { // if we cant find him
        return failure;
    }

    KeyValuePair kvp = searchByKeyInList(hash_table->cells[index], key);  // search in the linked list
    if (kvp == NULL) {  // we cant find him
        return failure;
    }

    return deleteNode(hash_table->cells[index],getKey(kvp)); // free the data from the linked list
}

// print func for the hash
status displayHashElements(hashTable hash_table) {
    if (!hash_table) {
        return failure;
    }
    for (int i = 0; i < hash_table->hashNumber; i++) {
        displayList(hash_table->cells[i]);

    }
    return success;
}

