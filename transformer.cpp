
#include <cstdio>
#include <iostream>
#include <algorithm>

#include "RELATION_ENGINE.h"
#include "TRANSFORMER.h"

// Unique node identity generator
namespace {
    unsigned long long nextNodeID = 1;

    void assignNodeID(SymbolicNode* node) {

        if (node == nullptr || node->nodeID != 0) {
            return;
        }

        node->nodeID = nextNodeID++;

        printf("Assigned Node ID: %llu\n", node->nodeID);
    }
}

Transformer::Transformer() {
    printf("Transformer initialized\n");
}

void Transformer::_processTransformer() {

    RelationEngine* relation = new RelationEngine();

    relation->observe();

    if (relation->observer == true) {
        printf("Observer is true\n");

        SymbolicNode* node = new SymbolicNode();
        createNeuralTransformation(node);
    }
    else {
        printf("Observer is false\n");
    }

    std::vector<SymbolicNode*> facts;

    relation->processRelations(facts);

    delete relation;

    printf("Processing Transformer\n");
}

void Transformer::createNeuralTransformation(SymbolicNode* node) {

    if (node == nullptr) {
        return;
    }

    printf("Creating neural transformation in Transformer\n");

    SymbolicNode* newNode = new SymbolicNode();

    newNode->information = node->information;
    newNode->activationLevel = node->activationLevel;
    newNode->children = node->children;

    neuronsGrowth(newNode);

    printf("Creating neural transformation in Transformer\n");

    delete node;
    node = nullptr;
}

void Transformer::updateNodeActivation(SymbolicNode* node) {

    if (node == nullptr) {
        return;
    }

    node->activationLevel = std::min(
        1.0,
        static_cast<double>(node->observationCount) / 10.0
    );

    printf("Activation Level: %.2f\n", node->activationLevel);
}

void Transformer::neuronProcessing(
    const std::string& observation,
    std::vector<SymbolicNode*>& neurons
) {

    printf("\nProcessing observation in Transformer: %s\n",
           observation.c_str());

    for (SymbolicNode* neuron : neurons) {

        if (neuron == nullptr) {
            continue;
        }

        if (!std::holds_alternative<std::string>(neuron->information)) {
            continue;
        }

        const std::string& existingInformation =
            std::get<std::string>(neuron->information);

        if (existingInformation == observation) {

            printf("Existing neuron recognized: %s\n",
                   existingInformation.c_str());

            updateNodeActivation(neuron);

            break;
        }
    }

    printf("Neuron processing completed.\n");
}

// Basic neuron growth and identity assignment
void Transformer::neuronsGrowth(SymbolicNode* node) {

    if (node == nullptr) {
        return;
    }

    assignNodeID(node);

    printf(
        "Neuron registered: Node ID %llu\n",
        node->nodeID
    );
}

// P&C: Explore combinations of the newly registered neuron
// with all other existing neurons.
void Transformer::neuronsGrowth(
    SymbolicNode* node,
    std::vector<SymbolicNode*>& neurons
) {

    if (node == nullptr) {
        return;
    }

    neuronsGrowth(node);

    unsigned int combinationCount = 0;

    printf("\n--- P&C Exploration ---\n");

    for (SymbolicNode* existingNode : neurons) {

        if (existingNode == nullptr || existingNode == node) {
            continue;
        }

        combinationCount++;

        printf(
            "Combination %u: Node %llu <-> Node %llu\n",
            combinationCount,
            existingNode->nodeID,
            node->nodeID
        );

        printf(
            "Possible orientations: %llu -> %llu | %llu -> %llu\n",
            existingNode->nodeID,
            node->nodeID,
            node->nodeID,
            existingNode->nodeID
        );
    }

    printf(
        "Total candidate combinations: %u\n",
        combinationCount
    );

    printf("No relationship established without evidence.\n");
    printf("--- P&C Exploration Completed ---\n");
}
