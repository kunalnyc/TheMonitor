
#include <fstream>
#include <string>
#include <cstdio>
#include <algorithm>
#include "relation_engine.h"
#include "transformer.h"

RelationEngine::RelationEngine() {
    printf("RelationEngine initialized\n");
    observer = false;
}

void RelationEngine::observe() {
    observer = true;
    printf("Observer state set to true\n");
}

// Helper to read value after a JSON key
static std::string extractJsonString(const std::string& line, const std::string& key) {
    std::string searchKey = "\"" + key + "\"";
    size_t keyPos = line.find(searchKey);
    if (keyPos == std::string::npos) return "";

    size_t colonPos = line.find(':', keyPos + searchKey.size());
    if (colonPos == std::string::npos) return "";

    size_t firstQuote = line.find('"', colonPos + 1);
    if (firstQuote == std::string::npos) return "";

    size_t secondQuote = line.find('"', firstQuote + 1);
    if (secondQuote == std::string::npos) return "";

    return line.substr(firstQuote + 1, secondQuote - firstQuote - 1);
}

void RelationEngine::_fetchObservations() {

    printf("Fetching observations in RelationEngine\n");

    if (!observationFile.is_open()) {
        observationFile.open("data/conversation.txt");

        if (!observationFile) {
            printf("Failed to open data/conversation.txt\n");
            return;
        }
    }

    while (std::getline(observationFile, currentObservation)) {

        if (currentObservation.empty()) {
            continue;
        }

      //  printf("\nObservation: %s\n", currentObservation.c_str());

        bool newObservations = getNewObservations();

        if (newObservations) {
            _processNewObservations(currentObservation);
        }
        else {
            _processObservations(currentObservation);
        }
    }

    if (observationFile.eof()) {
        printf("\nAll observations processed.\n");
        observationFile.close();
    }
}

void RelationEngine::_processNewObservations(const std::string& observation) {

    printf("Processing new observation: %s\n", observation.c_str());

    observationRecords.push_back({observation, 1});

    SymbolicNode* newNode = new SymbolicNode();
    newNode->information = observation;
    newNode->observationCount = 1;
    newNode->activationLevel = 0.1;

   facts.push_back(newNode);

// Register neuron and explore P&C combinations
transformer.neuronsGrowth(newNode, facts);

_learnFromObservation(newNode);
}

void RelationEngine::updateNodeActivation(SymbolicNode* node) {

    if (node == nullptr) {
        return;
    }

    node->activationLevel = std::min(
        1.0,
        static_cast<double>(node->observationCount) / 10.0
    );

    printf("Updated activation level for node %llu: %f\n",
           node->nodeID,
           node->activationLevel);
}

void RelationEngine::_learnFromObservation(SymbolicNode* node) {

    if (node == nullptr) {
        return;
    }

    printf("Learning from observation: %s\n",
           std::get<std::string>(node->information).c_str());

           std::string observationStr = std::get<std::string>(node->information);
           if(observationStr.find("error") != std::string::npos) {
               printf("Error detected in observation: %s\n", observationStr.c_str());
           }

        transformer.neuronProcessing(observationStr, facts);        
    }

void RelationEngine::_processObservations(const std::string& observation) {

    for (size_t i = 0; i < observationRecords.size(); i++) {

        if (observationRecords[i].information == observation) {

            observationRecords[i].observationCount++;

            printf("Observation Count: %u\n",
                   observationRecords[i].observationCount);

            if (i < facts.size() && facts[i] != nullptr) {

                facts[i]->observationCount =
                    observationRecords[i].observationCount;

                transformer.updateNodeActivation(facts[i]);
            }

            return;
        }
    }
}

bool RelationEngine::getNewObservations() {

    for (const ObservationRecord& record : observationRecords) {

        if (record.information == currentObservation) {
            return false;
        }
    }

    return true;
}

void RelationEngine::processRelations(std::vector<SymbolicNode*> facts) {

    if (observer) {
        printf("Processing relations with observer active\n");
        _fetchObservations();
    }
    else {
        printf("Processing relations with observer inactive\n");
    }

    printf("Processing relations in RelationEngine\n");
}
