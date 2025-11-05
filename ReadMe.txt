The project involves building generic data structures. 
We will implement a linked list, a key-value pair structure, a hash table, and a multi-value hash table.
The data structures represent a daycare system for managing Jerrys within the system. 
The Jerrys and planets are stored in linked lists. 
The hash table maps Jerry names as keys and holds pointers to their structures. 
The multi-value hash table maps attribute names as keys and holds pointers to linked lists of Jerrys possessing those attributes.
The user menu allows selecting various options that interact with the data structures. 
To maintain generality, wrapper functions are implemented in the menu to create the structures accordingly.
In any case of failure during menu operations, the program ensures memory cleanup and terminates safely.
