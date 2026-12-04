#ifndef TRANSFORMER_H
#define TRANSFORMER_H
 
#include <string>
#include <vector>
#include <variant>

using NodeData = std::variant<
    int,
    long long,
    double,
    bool,
    char,
    std::string
>;

struct SymbolicNode {

    // Unique node identity
    unsigned long long nodeID = 0;

    // Information stored inside the node
    NodeData information;

    // Activation level
    double activationLevel = 0.0;

    // observation count for the node
    unsigned int observationCount = 0;

    // Connected information nodes
    std::vector<SymbolicNode*> children;
};


class Transformer {
public:
    Transformer();
    void _processTransformer(); // Declaration of the _processTransformer function
    void createNeuralTransformation(SymbolicNode* node); // Declaration of the createNeuralTransformation function
void neuronsGrowth(SymbolicNode* node);

void neuronsGrowth(
    SymbolicNode* node,
    std::vector<SymbolicNode*>& neurons
);
    void neuronProcessing(const std::string& observation, std::vector<SymbolicNode*>& neurons); // Declaration of the neuronProcessing function
    void updateNodeActivation(SymbolicNode* node);
};

#endif // TRANSFORMER_H