JerryBoree: JerryBoreeMain.o Jerry.o LinkedList.o KeyValuePair.o HashTable.o MultiValueHashTable.o
	gcc JerryBoreeMain.o Jerry.o LinkedList.o KeyValuePair.o HashTable.o MultiValueHashTable.o -o JerryBoree
	
JerryBoreeMain.o: JerryBoreeMain.c Defs.h Jerry.h LinkedList.h KeyValuePair.h HashTable.h MultiValueHashTable.h
	gcc -c JerryBoreeMain.c Defs.h Jerry.h LinkedList.h KeyValuePair.h HashTable.h MultiValueHashTable.h
	
Jerry.o: Jerry.c Jerry.h Defs.h
	gcc -c Jerry.c Jerry.h Defs.h
	
LinkedList.o: LinkedList.c LinkedList.h Defs.h
	gcc -c LinkedList.c LinkedList.h Defs.h
	
KeyValuePair.o: KeyValuePair.c KeyValuePair.h Defs.h 
	gcc -c KeyValuePair.c KeyValuePair.h Defs.h
	
HashTable.o: HashTable.c HashTable.h LinkedList.h Defs.h KeyValuePair.h 
	gcc -c HashTable.c HashTable.h LinkedList.h Defs.h KeyValuePair.h
	
MultiValueHashTable.o: MultiValueHashTable.c MultiValueHashTable.h Defs.h LinkedList.h KeyValuePair.h HashTable.h 
	gcc -c MultiValueHashTable.c MultiValueHashTable.h Defs.h LinkedList.h KeyValuePair.h HashTable.h 
	
Clean:
	rm -f *.o JerryBoree
	