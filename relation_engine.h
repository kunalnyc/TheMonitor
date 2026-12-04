#ifndef RELATION_ENGINE_H
#define RELATION_ENGINE_H

class RelationEngine {
public:
    bool observer; // Observer variable to track the state of the observer
    RelationEngine();
    void observe(); 
    bool getNewObservations(); // Declaration of the getNewObservations function    
    void processRelations();
    
    void _fetchObservations(); // Declaration of the _fetchObservations function
    void _processObservations(); // Declaration of the _processObservations function
    void _processNewObservations(); // Declaration of the _processNewObservations function
};

#endif // RELATION_ENGINE_H