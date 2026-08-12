#include "node.h"
#include "utils.h"
#include "matrix.h"
#include <print>

int main()
{
    Node* node = new ArrayNode<int>(10);
    NodeInfo info = node->getInfo();
    std::print("Node Type: {}\n", static_cast<int>(node->getType()));
    std::print("Node Size: {}\n", info.size);
    std::print("Node Capacity: {}\n", info.capacity);
    delete node;

    PreventFalseSharing<int, double> pfs;
    pfs.first = 42;
    pfs.second = 3.14;
    std::print("PreventFalseSharing first: {}\n", pfs.first);
    std::print("Size of PreventFalseSharing: {}\n", sizeof(pfs));
    return 0;
}