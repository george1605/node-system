#include "node.h"
#include <print>

int main()
{
    Node* node = new ArrayNode<int>(10);
    NodeInfo info = node->getInfo();
    std::print("Node Type: {}\n", static_cast<int>(node->getType()));
    std::print("Node Size: {}\n", info.size);
    std::print("Node Capacity: {}\n", info.capacity);
    ((ArrayNode<int>*)node)[2] = 10;
    std::print("Node[2]: {}\n", static_cast<ArrayNode<int>*>(node)->operator[](2));
    delete node;
    return 0;
}