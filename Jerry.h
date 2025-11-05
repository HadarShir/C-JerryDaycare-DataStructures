#ifndef Jerry_h
#define Jerry_h
#include "Defs.h"


//Define Planet struct
typedef struct Planet {
    char* name;
    float x,y,z;
} Planet;

//Define Origin struct
typedef struct Origin {
    char* name;
    Planet* planet;
} Origin;

//Define physical attribute struct
typedef struct PhysicalsCharacteristics {
    char* name;
    float value;
} Physicals ;

// Define Jerry struct
typedef struct Jerry {
    char* id;
    int happiness;
    Origin *origin;
    Physicals **physical;
    int num_Physical;
} Jerry;




// Create func

// create a new jerry object
Jerry* createJerry(const char* id, int happiness, char* origin, Planet* planet);
// create a new planet object
Planet* createPlanet(const char* name, float x, float y, float z);
// create a new origin object
Origin* createOrigin(const char* name, Planet* planet);
// create a new physical object
Physicals* createPhysical(const char* name, float value);


//Physical characteristic func
//checks if a physical characteristic exists for the Jerry object
bool hasPhysical(Jerry* jerry, const char* physical_name);
//adds a new physical characteristic to the jerry object
status addPhysical(Jerry* jerry, Physicals* new_physical);
//remove a physical characteristic from the jerry object
status removePhysical(Jerry* jerry, const char* physical_name);

// Print func
// prints all details about jerry
status printJerry(Jerry* jerry);
// print all detalis of planet
status printPlanet(Planet* planet);

// Free func
//frees memory allcated for the Jerry object
void freeJerry(Jerry* jerry);
// frees memory allocated for the planet object
void freePlanet(Planet* planet);
// frees memory allcated for the origin object
void freeOrigin(Origin* origin);
// frees memory allcated for the physical object
void freePhysicals(Physicals* physical);

#endif