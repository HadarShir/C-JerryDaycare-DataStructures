#ifndef KeyValuePair_H
#define KeyValuePair_H
#include "Defs.h"

typedef struct KeyValuePair_s* KeyValuePair;

// allocates memory for the pair and set its key and val
KeyValuePair createKeyValuePair(Element key, Element value,CopyFunction copyKey,CopyFunction copyValue,
                                FreeFunction freeKey, FreeFunction freeValue,PrintFunction printKey,PrintFunction printValue,
                                EqualFunction equalKey);
// free all the memory
status destroyKeyValuePair(Element kvp);

//create a copy of the struct
Element copyKeyValuePair(Element kvp) ;

// check if the key val equal
bool isEqualKey(Element kvp, Element element) ;

// return the val
Element getValue(KeyValuePair kvp) ;

// return the key
Element getKey(KeyValuePair kvp) ;

// print func for the key
void displayKey(KeyValuePair kvp) ;

// print func for the val
void displayValue(KeyValuePair kvp) ;

//print func for the pair
status displaypair(Element kvp) ;

#endif