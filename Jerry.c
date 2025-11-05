
#include "Defs.h"
#include "Jerry.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

//func to add jerry
Jerry* createJerry(const char* id, int happiness, char* neworigin, Planet* newplanet){
  if(id == NULL || neworigin == NULL || newplanet == NULL) {
    return NULL;
  }
  Jerry *new_jerry = (Jerry*)malloc(sizeof(Jerry)); // memory for new jerry
  if (new_jerry == NULL){
    return NULL;
  }

  // allocate memory for the id by copy the id
  new_jerry->id = strdup(id);
  if (new_jerry->id == NULL){
    freeJerry(new_jerry); // free the jerry if allocation failed
    return NULL;
  }
  // definition
  new_jerry->origin = createOrigin(neworigin,newplanet);
  if (new_jerry->origin == NULL) {
    freeJerry(new_jerry);
    return NULL;
  }
  new_jerry->happiness = happiness;
  new_jerry->physical = NULL;
  new_jerry->num_Physical=0;

  return new_jerry;
}

// free all the memory allocated for Jerry
void freeJerry(Jerry* jerry){
  if(jerry == NULL){
    return ;
  }

  if(jerry-> id  != NULL){
    free(jerry-> id); // free the name pointer
  }
  freeOrigin(jerry->origin); // free the pointer and the strust
  if (jerry->physical != NULL){
    for (int j = 0; j < jerry->num_Physical; j++){
      if (jerry->physical[j] != NULL){
        // call the func freePhysicals to free the struct the func will free the name and val
        freePhysicals(jerry->physical[j]);
      }
    }
    // free the array pointer
    free(jerry->physical);
  }
// free thr struct
  free(jerry) ;

  }


// func to create a planet struct
Planet* createPlanet(const char* name, float x, float y, float z){
  if(name == NULL) {
    return NULL;
  }

  Planet *new_planet = (Planet *)malloc(sizeof(Planet)); // make memory for new planet
  if(new_planet == NULL){
    return NULL;
  }
  // make memory by copy the name
  new_planet->name = strdup(name);
  if(new_planet->name == NULL) {
    freePlanet(new_planet);  // free the memory if the allocation failed
    return NULL;
  }
  // define the field
  new_planet->x = x;
  new_planet->y = y;
  new_planet->z = z;

  return new_planet;
}

// free all the memory allocated for planet
void freePlanet(Planet* planet){
  if(planet == NULL){
    return ;
  }
  free(planet->name); // free the name pointer
  free(planet); // free the struct pointer

}



// create Physicals struct
Physicals* createPhysical(const char* name, float value){
  if(name == NULL) {
    return NULL;
  }

  Physicals* new_physical = (Physicals*)malloc(sizeof(Physicals)); //make memory
    if (new_physical == NULL){
      return NULL;
    }

  new_physical->name = strdup(name);  // make memory by copy
    if (new_physical->name == NULL){
      freePhysicals(new_physical);  // free the memory if allocation failed
      return NULL;
    }
  // define the value
  new_physical->value = value;

  return new_physical;
}

// free all the memory allocated to Physicals
void freePhysicals(Physicals* physical) {
  if(physical == NULL){
    return ;
  }
  free(physical->name);
  free(physical);
}



// the func check if jerry has the physical by name
bool hasPhysical(Jerry* jerry, const char* physical_name){
  if(jerry == NULL || physical_name == NULL) {
    return false;
  }
  // loop on the physical array
  for (int i = 0; i < jerry -> num_Physical; i++) {
      if (strcmp(jerry -> physical[i] -> name, physical_name) == 0) {
        return true;
      }
    }
    return false;
}


// the func add physical to jerry, return status. success if the physical added or failure if not
status addPhysical(Jerry* jerry, Physicals* new_physical){
  if(jerry == NULL || new_physical == NULL) {
    return failure;
  }
  if (hasPhysical(jerry, new_physical->name)) {
    return failure; // already exist
  }
  if (jerry ->physical == NULL) {
    jerry ->physical = malloc(sizeof(Physicals*)); //allocates memory for the first
    if (jerry ->physical == NULL) {
      return failure;
    }
    jerry ->physical[0] = new_physical;
    jerry ->num_Physical = 1;
  }
  else {
    // update the size of the array
    Physicals **physical_temp = realloc(jerry->physical, (jerry -> num_Physical + 1) * sizeof(Physicals));
    if (physical_temp == NULL) {
      return failure;
    }
    jerry->physical = physical_temp; //update the pointer
    jerry->physical[jerry -> num_Physical] = new_physical; //add in the right place
    jerry->num_Physical++;
  }
  return success;
}

// the func remove physical to jerry, return status. success if the physical removed or failure if not
status removePhysical(Jerry* jerry, const char* physical_name){
 /// if (!hasPhysical(jerry, physical_name)) {
    //return failure; // not exist
  //}
  if(jerry == NULL || physical_name == NULL) {
    return failure;
  }

  int found = 0;
  // search by name in the array
  for (int i = 0; i < jerry -> num_Physical; i++) {
    if (jerry->physical[i] != NULL && strcmp (jerry->physical[i]->name, physical_name) == 0) {
        freePhysicals(jerry->physical[i]);

        //arrrange the array
        for (int j = i; j < jerry -> num_Physical-1; j++){
          jerry->physical[j] = jerry->physical[j + 1];
        }
        jerry -> num_Physical--;
        found = 1;
        break; // we found and remove - end loop
      }
    }
  if (!found){
    return failure;
  }

  // allocated memory ti the new array
  Physicals ** temp = realloc(jerry->physical, (jerry -> num_Physical) * sizeof(Physicals));
  if (temp == NULL && jerry -> num_Physical > 0) {
    return failure;
  }

  jerry->physical = temp;
  return success;
}


// func that create a origin struct
Origin* createOrigin(const char* name, Planet* planet){
  if(planet == NULL || name == NULL) {
    return NULL;
  }
  Origin* newOrigin = (Origin*)malloc(sizeof(Origin)); // make memory for origin
  if (newOrigin == NULL){
    return NULL;
  }
  // make memory by copy
  newOrigin -> name = strdup(name);
  if (newOrigin -> name == NULL){
    freeOrigin(newOrigin); // free the memory if we cant allocated memory to name
    return NULL;
  }
  // define planet
  newOrigin -> planet = planet;
  return newOrigin;
}

void freeOrigin(Origin* origin){
  if (origin == NULL){
    return ;
  }
  if (origin->name != NULL){
     free(origin->name); // free the pointer name
  }
   free(origin); // free the struct
}

// print the all the info about Jerry

status printJerry(Jerry* jerry){
  if (jerry == NULL){
    return failure;
  }
  //printing by format
  printf("Jerry , ID - %s : \n", jerry -> id);
  printf("Happiness level : %d \n", jerry -> happiness);
  printf("Origin : %s \n", jerry -> origin -> name);
  printf("Planet : %s (%.2f,%.2f,%.2f) \n",
         jerry -> origin -> planet -> name,
         jerry -> origin -> planet -> x,
         jerry -> origin -> planet -> y,
         jerry -> origin -> planet -> z);


  if (jerry -> num_Physical > 0 ) {
    printf("Jerry's physical Characteristics available : \n\t");
    // print all the physical Characteristics
    for (int i = 0; i < jerry -> num_Physical; i++)  {
      printf("%s : %.2f" ,jerry -> physical[i]->name, jerry -> physical[i]->value);
      if (i < jerry -> num_Physical - 1) {
          printf(" , ");
      }
    }
    printf("\n");  // new line in the end of the printing
  }
  return success;
}

status printPlanet(Planet* planet){
  if (planet == NULL){
    return failure;
  }
  printf("Planet : %s (%.2f,%.2f,%.2f) \n",
           planet -> name,
           planet -> x,
           planet -> y,
           planet -> z);
  return success;
}





