## Data Structures Node System

### A simple composition & inheritance inspired system where every structure is a Node

Every node inherits from an abstract class node and implements necessary functions.
The Node class is intentionally lightweight (only with `getType` and `getInfo` methods) to prevent Liskov substitution violations. 

The system uses C++20 and later features such as concepts and more. Working towards integrating more c++ features such as simd support for speeding up array copying / initialization etc. or `std::optional<T&>` instead of C style `NULL`.  

The project is still in alpha and can change at any point. The current code is for demo purposes.