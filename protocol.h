#include "node.h"
#include <cstdint>
#include <optional>
#include <any>

enum class RequestType
{
    Create,
    Update,
    Retrieve,
    Delete,
    Drop,
    Test,
    Other
};

struct Path
{
    std::size_t loc;
    std::optional<std::reference_wrapper<const Path>> next;
};

struct Request
{
    RequestType type;
    std::any value;
    Path path;
    void* other;
};

struct Response
{

};

class RequestSolverNode : public Node 
{
    virtual Response solve(const Request& req) = 0;
};