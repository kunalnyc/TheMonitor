#ifndef RELATION_ENGINE_H
#define RELATION_ENGINE_H

#include "TRANSFORMER.h"

#include <string>
#include <vector>
#include <fstream>

struct ObservationRecord {
    std::string information;
    unsigned int observationCount = 1;
};

class RelationEngine {
public:
    bool observer; // Observer variable to track the state of the observer
    RelationEngine();
    void observe(); 
    bool getNewObservations(); // Declaration of the getNewObservations function    
    void processRelations(std::vector<SymbolicNode*> facts); // Declaration of the processRelations function
    void _fetchObservations(); // Declaration of the _fetchObservations function
    void _processNewObservations(const std::string& observation);
    void _processObservations(const std::string& observation);
    void _learnFromObservation(SymbolicNode* node); // Declaration of the _learnFromObservation function
    void updateNodeActivation(SymbolicNode* node);

private:
    Transformer transformer; // Instance of the Transformer class to handle neural processing
    std::ifstream observationFile;
    std::string currentObservation;
    std::vector<SymbolicNode*> facts;
    std::vector<ObservationRecord> observationRecords; // Vector to store observation records
};

#endif // RELATION_ENGINE_H