#include <assert.h>
#include <stdio.h>
#include "KeyValuePair.h"
#include "Defs.h"
#include "LinkedList.h"
#include  "HashTable.h"
#include "MultiValueHashTable.h"
#include "Jerry.h"
#define maxsize 300

// helper func for read the confi file, read separately jerry, plannet, physical
Physicals* readPhysicals(char* line);
Jerry* readJerry(char* line,LinkedList planetslist);
Planet* readPlanet(char* line);

// helper func for sending correct func to create multi and hash: Equal
bool EqualFunctionJerry(Jerry *jerry1,  Jerry *jerry2) ;
bool EqualFunctionPlanet(Planet *planet1, Element planet2);
bool ElementEqualFunctionJerry(Element element1, Element element2) ;
bool EqualFunctionJerryIDOrPhysicalName(Element element1, Element element2) ;
bool ElementEqualFunctionPlanet(Element element1, Element element2);

// helper func for sending correct func to create multi and hash: Copy
Element copyJerryElement(Element element);
Element copyPlanetElement(Element element) ;
Element copyStrElement(Element element);
Element deepCopyElement(Element element);

// helper func for sending correct func to create multi and hash: Print
void freeJerryElement(Element element);
void freePlanetElement(Element element);
status printJerryElement(Element element);
status printPlanetElement(Element element);
void printStrElement(Element element);

// helper func for sending correct func to create multi and hash: Free
status freeStrElement(Element element);
status freeElemFake(Element element);

// helper func for hash func
int strToNum(Element element);

// helper func to find the size of multi and hash
bool IsPrime(int number);
int FindPrimeNumber(int number) ;

// free all the struct
void freeall(LinkedList planetslist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p) ;

// read the confi and count num of jerry
int readConfiFile(char *path,int num_of_planets,LinkedList planetslist,LinkedList jerrylist);


// func to menu
//case 1 - leaving Jerry in day care
void TakeJerryFromMe(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p);
Element findPlanetByName(LinkedList planets, char* name);
// case 2 - add physical
void AddPhysicalToJerry(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p);
// case 3 - remove physical
void RemovePhysicalToJerry(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p);
//case 4 - Take Jerry back home
void GiveJerryBack(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p);
// case 5 - give a similar Jerry
void GiveSimilarJerry(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p);
// case 6 - Give the saddest Jerry
void GiveMeSadJerry(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p);
int findSaddestJerryIndex(LinkedList list);
// case 7 - menu of info about day care
void ShowInfoAboutDayCare(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p);
//case 8 - menu of different game
void JerryPlay(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p);
void updateHappines(Jerry* tempjerry,int Add ,int Sub,int threshold) ;
// remove Jerry from all the struct
status removeJerryFromAllStruct(LinkedList planetlist, LinkedList jerrylist,Jerry *jerry,MultiValueHashTable mht_p, hashTable hash_table );


int main( int argc, char* argv[]) {
    if(argc<3) {  // valid of argc
        return 1;
    }
    int num_of_planets = atoi(argv[1]);
    char * path = argv[2];
    if (num_of_planets < 1) {
        return 1;
    }

    // create linked lists to Jerry and Planet before reading the file - adding in the reading each planet and jerry to struct

    LinkedList jerrylist = createLinkedList(copyJerryElement,(FreeFunction)freeJerryElement,(PrintFunction)printJerryElement,(EqualFunction)ElementEqualFunctionJerry);
    if (jerrylist == NULL) { // we failed to create linked list
        printf("Memory Problem in jerrylist ");
        exit(1);
    }

    LinkedList planetlist = createLinkedList(copyPlanetElement,(FreeFunction)freePlanetElement,(PrintFunction)printPlanetElement,(EqualFunction)ElementEqualFunctionPlanet);
    if(planetlist == NULL) { // we failed to create linked list
        printf("Memory Problem in planetlist ");
        destroyList(jerrylist);  // free the memory that already allocated
        exit(1);
    }

    int num_of_jerries, num_of_Physical = 0 ; // for hashNumber

    // call the read file func and count num of jerry for the size of hash and multi
    num_of_jerries = readConfiFile(path, num_of_planets, planetlist, jerrylist);

    // find num of physicals for multi
    for (int i = 0; i < num_of_jerries; i++) {
        num_of_Physical = num_of_Physical + ((Jerry*)getDataByIndex(jerrylist,i))->num_Physical;
    }

    // create hash for the Jerry (key = id, val = linked list every node point to Jerry struct - the real memory is in the linked list - so I create "fake free",
    // the size of the hash is the first Prime num that bigger from num of Jerry - minimizing collisions
    hashTable hash_table = createHashTable((CopyFunction)copyStrElement,(FreeFunction)freeElemFake,(PrintFunction)printStrElement,
        (CopyFunction)copyJerryElement,(FreeFunction)freeElemFake,(PrintFunction)printJerryElement,(EqualFunction)EqualFunctionJerryIDOrPhysicalName,(TransformIntoNumberFunction)strToNum,FindPrimeNumber(num_of_jerries));

    // create Multihash for the Physical (key = name, val = pointer the all Jerry that have - the real memory is in the linked list - so I create "fake free",
    // the size of the MUltihash is the first Prime num that bigger from num of Physicals - minimizing collisions
    MultiValueHashTable mht_p = createMultiValueHashTable((CopyFunction)deepCopyElement,(FreeFunction)freeStrElement,(PrintFunction)printStrElement,(CopyFunction)copyJerryElement,
        (FreeFunction)freeElemFake,(EqualFunction) ElementEqualFunctionJerry ,(EqualFunction)EqualFunctionJerryIDOrPhysicalName,(PrintFunction)printJerryElement,(TransformIntoNumberFunction) strToNum, FindPrimeNumber(num_of_Physical));

    // adding to hash and multi
   for (int i = 0; i < getLengthList(jerrylist)  ;i++) {
       Jerry* temp = (Jerry*) getDataByIndex(jerrylist,i);
       addToHashTable(hash_table,temp->id,temp);
       for(int k = 0; k < temp->num_Physical;k++) {
           if(addToMultiValueHashTable(mht_p,temp->physical[k]->name,temp)==failure) {
               printf("Error adding to MultiValueHashTable\n");
               freeall(planetlist,jerrylist,hash_table,mht_p);
               exit(1);

           }
       }
   }

    // print the user menu

    int choice;
    int validChoice ;

    do {
        printf("Welcome Rick, what are your Jerry's needs today ? \n");
        printf("1 : Take this Jerry away from me \n");
        printf("2 : I think I remember something about my Jerry \n");
        printf("3 : Oh wait. That can't be right \n");
        printf("4 : I guess I will take back my Jerry now \n");
        printf("5 : I can't find my Jerry. Just give me a similar one \n");
        printf("6 : I lost a bet. Give me your saddest Jerry \n");
        printf("7 : Show me what you got \n");
        printf("8 : Let the Jerries play \n");
        printf("9 : I had enough. Close this place \n");

        validChoice = scanf("%d",&choice);
        if (validChoice != 1 ||choice < 1 || choice > 9){
            printf("Rick this option is not known to the daycare ! \n");
            while (getchar() != '\n') ;
            continue;
        }

        switch (choice) {
            case 1: { // Insert jerry to the system
                TakeJerryFromMe(planetlist,jerrylist,hash_table,mht_p);
                break;
            }
            case 2: { // add physical
                AddPhysicalToJerry(planetlist,jerrylist,hash_table,mht_p);
                break;
            }
            case 3: { // remove physical from jerry
                RemovePhysicalToJerry(planetlist,jerrylist,hash_table,mht_p);
                break;
            }
            case 4: { // remove jerry from the day care
                GiveJerryBack(planetlist,jerrylist,hash_table,mht_p);
                break;
            }
            case 5: {// adopt jerry that has the most similar physical val
                GiveSimilarJerry(planetlist,jerrylist,hash_table,mht_p);
                break;
            }
            case 6: { // remove the saddest
                GiveMeSadJerry(planetlist,jerrylist,hash_table,mht_p);
                break;
            }
            case 7: {
                ShowInfoAboutDayCare(planetlist,jerrylist,hash_table,mht_p);

            break; // back to tha main menu
            }
            case 8: {
                // let Jerry play
                JerryPlay(planetlist,jerrylist,hash_table,mht_p);

                break;
            }
            case 9: {
                printf("The daycare is now clean and close ! \n");
                freeall(planetlist,jerrylist,hash_table,mht_p);
                break;
            }

        }
    } while (choice != 9);
}


// find the Jerry that have the least amount of happy
int findSaddestJerryIndex(LinkedList list) {
    int saddest_val = 101 ;
    int happy_val ;
    int index = 0 ;
    for (int i = 0; i < getLengthList(list); i++) {
        Jerry* jerry = (Jerry*) getDataByIndex(list,i);
        happy_val = jerry->happiness;
        if (happy_val < saddest_val) {
            saddest_val = happy_val;
            index = i ;
        }
    }
    return index;
}

// manage the remove in the correct order
status removeJerryFromAllStruct(LinkedList planetlist, LinkedList jerrylist,Jerry *jerry,MultiValueHashTable mht_p, hashTable hash_table ){
    int physicalnum = jerry->num_Physical;
    char *physicalname = NULL;
    // remove from multi

    for(int i=0 ; i < physicalnum ; i++) {
        physicalname = jerry->physical[i]->name;
        if(removeFromMultiValueHashTable(mht_p,physicalname,jerry) == failure) {
            freeall(planetlist, jerrylist, hash_table, mht_p);
            return failure;
        }
    }

    // remove from hash
    if(removeFromHashTable(hash_table,jerry->id) == failure) {
        freeall(planetlist, jerrylist, hash_table, mht_p);
        return failure;
    }

    // remove from linklist
    if(deleteNode(jerrylist,(Element)jerry) == failure) {
        freeall(planetlist, jerrylist, hash_table, mht_p);
        return failure;
    }
    return success;
}

// given name return if exist in system
Element findPlanetByName(LinkedList planets, char* name) {
    if(!planets || !name ) {
        printf("Memory Problem");
    }
    Node curr = getHead(planets);
    while(curr != NULL) {
        Planet* planet =(Planet*)getData(curr);
        if(printf && strcmp(planet->name,name) == 0) {
            return (Element)planet;
        }
        curr = getNext(curr);
    }
    return NULL;
}

void freeJerryElement(Element element) {
    return freeJerry((Jerry *)element);
}
void freePlanetElement(Element element) {
    return freePlanet((Planet *)element);
}

Element copyStrElement(Element element) {
    if(!element) {
        return NULL;
    }
    return (char*)element;
}

Element deepCopyElement(Element element) {
   if(!element) {
       return NULL;
   }
   char* new_str = (char*)malloc(strlen((char *)element) + 1);
   if(!new_str) {
       printf("Memory Problem");
       return NULL;
   }
   strcpy(new_str,(char *)element);
   return new_str;
}

status freeStrElement(Element element) {
    if(!element) {
        printf("Memory Problem");
    }
    free((char *)element);
    return success;
}


void printStrElement(Element element) {
    printf("%s : \n",(char*)element); // must for displayKeyValuePair
}


//thous 3 func helper for read the confi :

Physicals* readPhysicals(char* line) {
    char name[300];
    float value;
    //process the data from the line
    sscanf(line+1 ,"%[^:]:%f", name, &value);
    Physicals *tempPhysicals = createPhysical(name, value);
    if(tempPhysicals == NULL) {

        return NULL;
    }
    return tempPhysicals;
}

Jerry* readJerry(char* line, LinkedList planetslist) {
    char id[300] ;
    int happiness;
    char Origin_name[300];
    char Planet_name[300];
    //process the data from the line
    sscanf(line,"%[^,], %[^,], %[^,], %d",id, Origin_name, Planet_name,&happiness);
    Planet* planet = searchByKeyInList(planetslist,Planet_name);
    if (planet == NULL) {
        return NULL;
    }
    return createJerry(id,happiness,Origin_name,planet);
}

Planet* readPlanet(char* line) {
    // temp var to store planet data and create
    char name[300];
    float x,y,z ;

    //process the data from the line
    sscanf(line, "%[^,], %f, %f, %f", name, &x, &y, &z);
    return createPlanet(name, x, y, z);
}

// compare between elem by name
bool EqualFunctionJerryIDOrPhysicalName(Element element1, Element element2) {
    if(strcmp((char*)element1,(char*)element2) == 0) {
        return true;
    }
    return false;
}

// compare Jerry by id
bool EqualFunctionJerry(Jerry *jerry1,  Jerry *jerry2) {
    if (jerry1 == NULL || jerry2 == NULL) {
        return false;
    }
    return (strcmp(jerry1->id, jerry2->id) == 0) ;
}

//compare planet to nameofplanet
bool EqualFunctionPlanet(Planet *planet1, Element planet2) {
    if (planet1 == NULL || planet2 == NULL) {
        return false;
    }
    return (strcmp(planet1->name,(char*)planet2) == 0);
}

bool ElementEqualFunctionJerry(Element element1, Element element2) {
    return EqualFunctionJerry((Jerry *)element1, (Jerry *)element2);
}

bool ElementEqualFunctionPlanet(Element element1, Element element2) {
    return EqualFunctionPlanet((Planet *)element1, element2);
}

Element copyJerryElement(Element element) {
    return (Jerry*)element ;
}
Element copyPlanetElement(Element element) {
    return (Planet*)element ;
}

// fake free - the real free in a different struct
status freeElemFake(Element element) {
    return success;
}

status printJerryElement(Element element) {
    return printJerry((Jerry*)element);
}
status printPlanetElement(Element element) {
    return printPlanet((Planet *)element);
}

// used to hash func
int strToNum(Element element) {
    char  *str = (char *) element;
    char *end;
    long result = strtol(str, &end, 10);
    if (*end != '\0') {
        return 0;
    }
    return (int)result;
}

// find prime num for hash and multi size
bool IsPrime(int number) {
   if (number <= 1 ) return failure ;
    for (int i = 2; i*i <= number; i++) {
        if (number % i == 0) {
            return failure;
        }
    }
    return success;
}
int FindPrimeNumber(int number) {
    int result = number + 1;
    while (!IsPrime(result)) {
        result++;
    }
    return result;

}


// free all the memory in Jerry day care
void freeall(LinkedList planetslist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p) {
    if (mht_p) {
        destroyMultiValueHashTable(mht_p);
        mht_p = NULL;
    }
    if (hash_table) {
        destroyHashTable(hash_table);
        hash_table = NULL;
    }
    if (jerrylist) {
        destroyList(jerrylist);
        jerrylist = NULL;
    }
    if (planetslist) {
        destroyList(planetslist);
        planetslist = NULL;
    }
    exit(0);
}

// read the confi file
int readConfiFile(char *path,int num_of_planets,LinkedList planetslist,LinkedList jerrylist) {

    FILE *file = fopen((path), "r");

    //opening the file for read only
    if (file == NULL) {
        printf("Error in opening file\n");
        fclose(file);
        return 1;
    }
    // buffer for reading

    char line[300];
    int mode = -1; // jerrymode = 1 planetmode = 0 startmode = -1
    int line_num = 0; //
    int num_of_jerries = 0; // return val



    while (fgets(line, sizeof(line), file)) { // scan th e lines
        line[strcspn(line, "\n")] = 0; // remove \n
        if(strcmp(line, "Planets") == 0) {
            mode = 0; // activate mode planet
            continue;
        }
        else if(strcmp(line, "Jerries") == 0) {
            mode = 1; // activate mode jerry
            continue;
        }


        if (mode == 0) { // planet

            // call the helper func that create Planet
            Planet *planet = readPlanet(line);
            if (planet==NULL) {
                printf("Memory Problem\n");
                freeall(planetslist,jerrylist,NULL,NULL); // we didnt create hash and multi so its ok to be Null
                fclose(file);
                exit(1);
            }
            // we want to add the planet to linked list
            if (appendNode(planetslist,planet) == failure) {
                printf("Memory Problem\n");
                freePlanet(planet);
                freeall(planetslist,jerrylist,NULL,NULL); // we didnt create hash and multi so its ok to be Null
                exit(1);
            }

            line_num++;



        }else if (mode == 1) {

            if(line[0] != '\t') { // not physical of jerry
                // call the helper func
                Jerry* jerry = readJerry(line,planetslist);

                if (jerry == NULL) { // we cant to create Jerry
                    printf("Memory Problem\n");
                    fclose(file);
                    freeall(planetslist,jerrylist,NULL,NULL);  // free all the memory
                    exit(1);
                }
                //we succsess to create Jerry so we wiil add him to linked list
                if ( (appendNode(jerrylist,jerry)) == failure) {
                    printf("Memory Problem\n");
                    free(jerry);  // free the struct
                    freeall(planetslist,jerrylist,NULL,NULL); // free all the memory
                    exit(1);
                }
                num_of_jerries++;
                jerry=NULL;
                line_num++;

            } else if (line[0] == '\t') { // its Physical
                // call to helper func
                Physicals* physicals = readPhysicals(line);
                if (physicals == NULL) { // we cant craete Physical
                    printf("Memory Problem\n");
                    fclose(file);
                    freeall(planetslist,jerrylist,NULL,NULL);  // free all the memory
                    exit(1);
                }

                Jerry* lastjerry = (Jerry*)getDataByIndex(jerrylist, getLengthList(jerrylist)-1);

                if(addPhysical(lastjerry,physicals)==failure) { // add the physical to the correct Jerry
                    freeall(planetslist,jerrylist,NULL,NULL);
                }
            }
        }
    }

    fclose(file);  // close the file
    return num_of_jerries;
}
// function to all cases


// case 1
void TakeJerryFromMe(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p){
    char jerryID[maxsize];
    printf("What is your Jerry's ID ? \n");
    scanf("%s",jerryID);
    // jerry already in the daycare
    if(lookupInHashTable(hash_table,jerryID) != NULL) {
        printf("Rick did you forgot ? you already left him here !\n");
        return ;
    }
    char planetname[maxsize];
    printf("What planet is your Jerry from ? \n");
    scanf("%s",planetname);
    Element foundplanet = findPlanetByName(planetlist,planetname);  // calls to the helper func
    if (!foundplanet) { // notexist
        printf("%s is not a known planet !\n",planetname);
        return;;
    }
    Planet* planet= (Planet*)foundplanet; // casting to planet
    printf("What is your Jerry's dimension ? \n");
    char dimension[maxsize];
    scanf("%s",dimension);
    printf("How happy is your Jerry now ? \n");
    int happiness;
    scanf("%d",&happiness);
    // we have all the info to create Jerry
    Jerry *jerry = createJerry(jerryID,happiness,dimension,planet);
    if (!jerry) {
        freeall(planetlist,jerrylist,hash_table,mht_p);  // we failed so free all the memory and close
    }
    // insert linklist
    if(appendNode(jerrylist,jerry)== failure) {
        freeall(planetlist, jerrylist, hash_table, mht_p); // we failed so free all the memory and close
    }
    // insert to hash
    if(addToHashTable(hash_table,jerry->id,jerry) == failure) {
        freeall(planetlist, jerrylist, hash_table, mht_p); // we failed so free all the memory and close
    }
    printJerry(jerry);  // print the jerry that we add
}

// case 2
void AddPhysicalToJerry(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p) {
    char jerryID[maxsize];
    printf("What is your Jerry's ID ? \n");
    scanf("%s",jerryID);
    Jerry *jerry = (Jerry*)lookupInHashTable(hash_table,jerryID);
    if (!jerry) {
        printf("Rick this Jerry is not in the daycare ! \n");
        return;;
    }
    // search the physical
    char physicalname[300];
    printf("What physical characteristic can you add to Jerry - %s ? \n", jerryID);
    scanf("%s",physicalname); // read the phy
    if (hasPhysical(jerry, physicalname)) {
        printf("The information about his %s already available to the daycare ! \n", physicalname);
        return;;
    }
    float value;
    printf("What is the value of his %s ? \n", physicalname);
    scanf("%f",&value);
    Physicals * selectedPhysical = NULL ;
    selectedPhysical = createPhysical(physicalname, value);
    if (selectedPhysical == NULL || addPhysical(jerry, selectedPhysical) == failure) {
        freePhysicals(selectedPhysical); // we failed so free all the memory and close
    }
    if(addToMultiValueHashTable(mht_p,physicalname,jerry) == failure) {
        freeall(planetlist, jerrylist, hash_table, mht_p); // we failed so free all the memory and close
    }
    printf("%s : \n", physicalname);
    displayMultiValueHashTable(mht_p,(Element)physicalname);

}
void RemovePhysicalToJerry(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p) {
    char jerryID[300] ;
    printf("What is your Jerry's ID ? \n");
    scanf("%s",jerryID);

    Element jerry = lookupInHashTable(hash_table,jerryID);  // check if Jerry exist
    if (!jerry) {
        printf("Rick this Jerry is not in the daycare ! \n");
        return;;
    }
    char physicalname[300];
    printf("What physical characteristic do you want to remove from Jerry - %s ? \n", jerryID);
    scanf("%s",physicalname);

    if (!hasPhysical(jerry, physicalname)) {
        printf("The information about his %s not available to the daycare ! \n", physicalname);
        return;;
    }
    if(removeFromMultiValueHashTable(mht_p,physicalname,jerry) == failure) {
        freeall(planetlist, jerrylist, hash_table, mht_p); // we failed so free all the memory and close
    }
    if(removePhysical(jerry, physicalname) == failure) {
        freeall(planetlist, jerrylist, hash_table, mht_p); // we failed so free all the memory and close
    }
    printJerry(jerry);
}

// case 4
void GiveJerryBack(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p) {
    char jerryID[300] ;
    printf("What is your Jerry's ID ? \n");
    scanf("%s",jerryID);
    Jerry *jerry = (Jerry*)lookupInHashTable(hash_table,jerryID);  // check if Jerry exist
    if (!jerry) {
        printf("Rick this Jerry is not in the daycare ! \n");
        return;
    }
    // call to helper func that realse all the memory of Jerry
    status status1 = removeJerryFromAllStruct( planetlist,  jerrylist, jerry, mht_p,  hash_table );
    if(status1 == success) {
        printf("Rick thank you for using our daycare service ! Your Jerry awaits ! \n");
        return;
    }else {
        freeall(planetlist, jerrylist, hash_table, mht_p); // we failed so free all the memory and close
        return;
    }
}

// case 5
void GiveSimilarJerry(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p) {
    char physicalname[300];
    printf("What do you remember about your Jerry ? \n");
    scanf("%s",physicalname);
    LinkedList similarJerry = lookupInMultiValueHashTable(mht_p,physicalname);  // check if Jerry exist
    if (!similarJerry) {
        printf("Rick we can not help you - we do not know any Jerry's %s ! \n",physicalname );
        return;
    }
    float value;
    printf("What do you remember about the value of his %s ? \n", physicalname);
    scanf("%f",&value);

    int index_similar = 0;
    float most_similar_val = value; // what he remember
    float temp_val = 0 ;
    for (int i =1 ; i< getLengthList(similarJerry); i++) {
        Jerry* tempjerry = (Jerry*) getDataByIndex(similarJerry,index_similar);
        // find the pysical in the jerry
        for (int j = 0; j < tempjerry->num_Physical; j++) {
            if(strcmp(tempjerry->physical[j]->name,physicalname) == 0) {
                temp_val = most_similar_val - tempjerry->physical[j]->value;

                if(temp_val<0) {
                    temp_val = temp_val * (-1);
                }

                if(temp_val<most_similar_val) {
                    most_similar_val = temp_val;
                    index_similar = i ;  // jerry index in the list jerry
                }
            }
        }
    }
    Jerry* jerry = (Jerry*) getDataByIndex(similarJerry,index_similar);
    printf("Rick this is the most suitable Jerry we found : \n");
    printJerry(jerry);
    printf("Rick thank you for using our daycare service ! Your Jerry awaits ! \n");

    status status1 = removeJerryFromAllStruct(planetlist, jerrylist, jerry, mht_p,  hash_table );
    if(status1 != success) printf("we have proble in case 5 cant remove from all struct");
}

// case 6
void GiveMeSadJerry(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p) {
    // no Jerries in day care
    if(getLengthList(jerrylist) == 0) {
        printf("Rick we can not help you - we currently have no Jerries in the daycare ! \n");
        return;;
    }
    // call to helper func that find the saddest index
    int index_sadJerry = findSaddestJerryIndex(jerrylist);
    Jerry* sadJerry = (Jerry*) getDataByIndex(jerrylist,index_sadJerry);
    printf("Rick this is the most suitable Jerry we found : \n");
    printJerry(sadJerry);
    printf("Rick thank you for using our daycare service ! Your Jerry awaits ! \n");
    status status1 = removeJerryFromAllStruct(planetlist, jerrylist, sadJerry, mht_p,  hash_table );
    if(status1 != success) printf("we have proble in case 5 cant remove from all struct");
    return;
}

//case 7
void ShowInfoAboutDayCare(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p) {
    // print info about Jerry
    printf("What information do you want to know ? \n");
    printf("1 : All Jerries \n");
    printf("2 : All Jerries by physical characteristics \n");
    printf("3 : All known planets \n");
    int c ;
    scanf("%d",&c);
    if (c < 1 || c > 3){
        printf("Rick this option is not known to the daycare ! \n");
        return;;
    }
    switch (c) {
        case 1 : { // print all Jerry
            if(getLengthList(jerrylist) == 0) {
                printf("Rick we can not help you - we currently have no Jerries in the daycare ! \n");
                break;
            }
            displayList(jerrylist);
            break;
        }
        case 2 : {
            char physicalname[300];
            printf("What physical characteristics ? \n");
            scanf("%s",physicalname);
            LinkedList list = lookupInMultiValueHashTable(mht_p,physicalname);
            if (!list) {
                printf("Rick we can not help you - we do not know any Jerry's %s ! \n",physicalname);
                break;
            }
            printf("%s \n",physicalname);
            displayMultiValueHashTable(mht_p,physicalname);
            break;
        }
        case 3 : {

            displayList(planetlist);
            break;
        }
        default:
            printf("Rick this option is not known to the daycare ! \n");
        break;
    }
}

// case 8
void JerryPlay(LinkedList planetlist,LinkedList jerrylist,hashTable hash_table,MultiValueHashTable mht_p) {
    if(getLengthList(jerrylist) == 0) {
        printf("Rick we can not help you - we currently have no Jerries in the daycare ! \n");
        return;;
    }
    printf("What activity do you want the Jerries to partake in ? \n");
    printf("1 : Interact with fake Beth \n");
    printf("2 : Play golf \n");
    printf("3 : Adjust the picture settings on the TV \n");
    int c1 ;
    scanf("%d",&c1);
    if (c1 < 1 || c1 > 3){
        printf("Rick this option is not known to the daycare ! \n");
        return;
    }
    // call to helper func to uptade the happiness for each case
    for(int i = 0; i<getLengthList(jerrylist); i++) {
        Jerry* tempjerry = (Jerry*)getDataByIndex(jerrylist,i);
        if(c1==1) {
            // 1 : Interact with fake Beth
            updateHappines(tempjerry,15,5,20);
        }else if(c1==2) { // 2: play golf
            updateHappines(tempjerry,10,10,50);
        }else if(c1==3) { // 3: watch tv
            updateHappines(tempjerry,20,0,0);
        }
    }
    printf("The activity is now over ! \n");
    displayList(jerrylist);
}


// help func for case 8
void updateHappines(Jerry* tempjerry,int Add ,int Sub,int threshold) {
    int happines = tempjerry->happiness;
    if(happines >= threshold) {
        happines += Add;
        if (happines > 100 ) happines = 100;
    }else {
        happines -= Sub;
        if (happines < 0) happines = 0;
    }
    tempjerry->happiness = happines;
}

