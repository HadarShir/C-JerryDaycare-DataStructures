#ifndef DEFS_H_
#define DEFS_H_
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef enum e_bool { false, true } bool;
typedef enum e_status { success, failure } status;

typedef void * Element;

typedef Element(*CopyFunction) (Element);
typedef status(*FreeFunction) (Element);
typedef status(*PrintFunction) (Element);
typedef int(*TransformIntoNumberFunction) (Element);  // המשתמש ממש, התוצאה כתובה בטבלת האש
typedef bool(*EqualFunction) (Element, Element);

// Status enum for func return values



#endif /* DEFS_H_ */
