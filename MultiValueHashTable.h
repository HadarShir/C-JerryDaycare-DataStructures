
#include "Defs.h"
#include "LinkedList.h"

typedef struct MultiValueHashTable_s *MultiValueHashTable ;

// create a multi hash struct
MultiValueHashTable createMultiValueHashTable(CopyFunction copyKey, FreeFunction freeKey,
  PrintFunction printKey, CopyFunction copyValue, FreeFunction freeValue,EqualFunction equalValue, EqualFunction equalKey,
  PrintFunction printValue, TransformIntoNumberFunction transformIntoNumber, int hashNumber);
// free all the memort we alloc in create
status destroyMultiValueHashTable(MultiValueHashTable multiValueHashTable);
// add to multi
status addToMultiValueHashTable(MultiValueHashTable multiValueHashTable, Element key, Element value);
// find the list bk key
LinkedList lookupInMultiValueHashTable(MultiValueHashTable multiValueHashTable, Element key);
// remove from the struct and free the memory
status removeFromMultiValueHashTable(MultiValueHashTable multiValueHashTable, Element key, Element value);
// print func for multi
status displayMultiValueHashTable(MultiValueHashTable multiValueHashTable, Element key);
