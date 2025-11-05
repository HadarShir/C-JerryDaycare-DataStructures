#include "KeyValuePair.h"
#include "Defs.h"

struct KeyValuePair_s {
  Element key;
  Element value;
  CopyFunction copyKey;
  CopyFunction copyValue;
  FreeFunction freeKey;
  FreeFunction freeValue;
  PrintFunction printKey;
  PrintFunction printValue;
  EqualFunction equalKey;
} ;


KeyValuePair createKeyValuePair(Element key, Element value,CopyFunction copyKey,CopyFunction copyValue,
                                FreeFunction freeKey, FreeFunction freeValue,PrintFunction printKey,PrintFunction printValue,
                                EqualFunction equalKey) {
  if(key == NULL || value == NULL || freeKey == NULL || freeValue == NULL || printKey == NULL || equalKey == NULL ) {
    return NULL;
  }
  KeyValuePair kvp = malloc(sizeof(struct KeyValuePair_s)); // allocate memory for the struct
  if(!kvp) { // check if the alloc sucsses
    return NULL;
  }
  //definition
  kvp->key =copyKey(key);
  kvp->value =copyValue( value);
  if(kvp->key == NULL || kvp->value == NULL) {
    if (kvp->key) free(kvp->key);
    if (kvp->value) free(kvp->value);
    free(kvp);
    return NULL;
  }
  kvp->copyKey = copyKey;
  kvp->copyValue = copyValue;
  kvp->freeKey = freeKey;
  kvp->freeValue = freeValue;
  kvp->printKey = printKey;
  kvp->printValue = printValue;
  kvp->equalKey = equalKey;
  return kvp ;
}
 // free al the memory of the struct
status destroyKeyValuePair(Element Kvp) {
  if(Kvp == NULL) {
    return failure;
  }
  KeyValuePair kvp = (KeyValuePair)Kvp ;
  if (kvp->freeKey && kvp ->key) {
    kvp->freeKey(kvp->key);  // use the free func for the key
  }
  if (kvp->freeValue && kvp ->value) {
    kvp->freeValue(kvp -> value); // use the free func for the val
  }

  free(kvp) ; // free the struct
   return success;
 }

// print the val
void displayValue(KeyValuePair kvp) {
  if(kvp == NULL) {
    return;
  }
  if(kvp->value != NULL) {
    kvp->printValue(kvp->value);
  }
}

// print the key
void displayKey(KeyValuePair kvp) {
  if(kvp == NULL) {
    return;
  }
  if(kvp->key != NULL) {
    kvp->printKey(kvp->key);
  }
}

// return the key from the struct
Element getKey(KeyValuePair kvp) {
  if(kvp == NULL) {
    return NULL;
  }
  return kvp->key;
}

// return the val from the struct
Element getValue(KeyValuePair kvp) {
  if(kvp == NULL) {
    return NULL;
  }
  return kvp->value;
}

// print the pair, using displayKey displayValue
status displaypair(Element Kvp) {
  if(Kvp == NULL) {
    return failure;
  }
  KeyValuePair kvp = (KeyValuePair)Kvp ;
  kvp->printKey(kvp->key);
  kvp->printValue(kvp->value);
  return success;
}

// check if the element are equal by comparing the keys
bool isEqualKey(Element Kvp, Element element) {
  if(Kvp == NULL || element == NULL) {
    return false;
  }
  KeyValuePair kvp = (KeyValuePair)Kvp ;
  return kvp->equalKey(kvp->key,element);
}

// create a deep copy
Element copyKeyValuePair(Element Kvp) {
  KeyValuePair kvp = (KeyValuePair)Kvp ;
  if(kvp == NULL) {
    return NULL;
  }
  KeyValuePair copy_kvp = malloc(sizeof(struct KeyValuePair_s));
  if(!copy_kvp) {
    return NULL;
  }
  copy_kvp->key = kvp->copyKey(kvp->key);
  if (copy_kvp->key == NULL) {
    free(copy_kvp);
    return NULL;
  }
  copy_kvp->value = kvp->copyValue(kvp->value);
  if (copy_kvp->value == NULL) {
    free(copy_kvp);
    return NULL;
  }

  copy_kvp->copyKey = kvp->copyKey;
  copy_kvp->copyValue = kvp->copyValue;
  copy_kvp->freeKey = kvp->freeKey;
  copy_kvp->freeValue = kvp->freeValue;
  copy_kvp->printKey = kvp->printKey;
  copy_kvp->printValue = kvp->printValue;
  copy_kvp->equalKey = kvp->equalKey;
  return copy_kvp;

}
