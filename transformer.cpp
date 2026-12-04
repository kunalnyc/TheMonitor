#include <cstdio>
#include <iostream>
#include "RELATION_ENGINE.h"

// Function to process the transformer
// This function initializes a Relation object and prints a message indicating that the transformer is being processed.
void _processTransformer() {

    RelationEngine* relation = new RelationEngine(); // Create a new Relation object

    relation->observe(); // Call the observe function to set the observer state

    if (relation->observer == true) {
        printf("Observer is true\n");
    } else {
        printf("Observer is false\n");
    }
    
    relation->processRelations();
    
    delete relation; // Clean up the allocated memory for the Relation object
    
    printf("Processing Transformer\n");
}
