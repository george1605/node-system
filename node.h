#pragma once
#include <string>
#include <cstdint>
#include <typeindex>
#include <typeinfo>
#include <stdexcept>
#include <concepts>
#include <atomic>
#include <functional>
#include <bitset>
#include <vector>
#include <memory>

enum class NodeType {   
    Array,
    LinkedList,
    DoubleLinkedList,
    Stack,
    Queue,
    BinaryTree,
    Heap,
    Graph,
    HashTable,
    Trie,
    Other
};

struct NodeInfo {
    std::size_t size;
    std::size_t capacity;
    std::type_index type;
    void* otherInfo; // Pointer to any additional information specific to the node type
    NodeInfo() : size(0), capacity(0), type(typeid(void)), otherInfo(nullptr) {}
};

class Node {
public:
    virtual ~Node() = default;
    virtual NodeType getType() const = 0;
    virtual NodeInfo getInfo() const = 0;
};

template <typename T>
class ArrayNode : public Node {
private:
    std::size_t size;
    std::size_t capacity;
    T* data;

public:
    typedef T* iterator;

    ArrayNode() : size(0), capacity(0), data(nullptr) {}
    ArrayNode(std::size_t initialCapacity) : size(0), capacity(initialCapacity), data(new T[capacity]) {}

    NodeType getType() const override {
        return NodeType::Array;
    }

    NodeInfo getInfo() const override {
        NodeInfo info;
        info.size = size;
        info.capacity = capacity;
        info.type = std::type_index(typeid(T));
        info.otherInfo = nullptr; // No additional info for ArrayNode
        return info;
    }

    ~ArrayNode() {
        if(data != nullptr)
            delete[] data;
    }

    T& operator[](std::size_t index) {
        if (index >= size) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }
    
    iterator begin() {
        return data;
    }

    iterator end() {
        return data + size;
    }
};

template <typename T>
class ArrayNodeRAII {
private:
    std::unique_ptr<T> data;
public:
    ArrayNodeRAII(std::size_t size) : data(new T[size]) {}
    T* get() { return data.get(); }
    ~ArrayNodeRAII() = default;
};

class LinkedListNode : public Node {
private:
    struct ListNode {
        int value;
        ListNode* next;
        ListNode(int val) : value(val), next(nullptr) {}
    };
    ListNode* head;
    std::size_t size;
public:
    LinkedListNode(): head(nullptr), size(0) {}
    LinkedListNode(int val): head(new ListNode(val)), size(1) {}

    NodeType getType() const override {
        return NodeType::LinkedList;
    }

    NodeInfo getInfo() const override {
        NodeInfo info;
        info.size = size;
        info.capacity = size; 
        info.type = std::type_index(typeid(int)); 
        info.otherInfo = nullptr; // No additional info for LinkedListNode
        return info;
    }

    ~LinkedListNode() {
        ListNode* current = head;
        while (current != nullptr) {
            ListNode* next = current->next;
            delete current;
            current = next;
        }
    }

    bool contains(int val) const {
        ListNode* c = head;
        while (c != nullptr) {
            if (c->value == val) {
                return true;
            }
            c = c->next;
        }
        return false;
    }

    void insert_first(int val)
    {
        ListNode* newNode = new ListNode(val);
        newNode->next = head;
        head = newNode;
        size++;
    }

    void insert_last(int val)
    {
        ListNode* newNode = new ListNode(val);
        if (head == nullptr) {
            head = newNode;
        } else {
            ListNode* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
        size++;
    }
};

class HashTableNode : public Node
{
private:
        std::size_t size;
        std::size_t capacity;
        std::vector<uint64_t> table; // Simple hash table using vector for demonstration
        std::function<std::size_t(uint64_t)> hashFunction = [](uint64_t key) { return key; }; // Simple hash function
        std::bitset<64> used; 
public:
    HashTableNode(std::size_t initialCapacity) : size(0), capacity(initialCapacity), table(initialCapacity, 0) {}

    NodeType getType() const override {
        return NodeType::HashTable;
    }

    NodeInfo getInfo() const override {
        NodeInfo info;
        info.size = size;
        info.capacity = capacity;
        info.type = std::type_index(typeid(uint64_t));
        info.otherInfo = nullptr; // No additional info for HashTableNode
        return info;
    }

    void insert(uint64_t key, uint64_t value) {
        if (size >= capacity) {
            throw std::overflow_error("Hash table is full");
        }
        std::size_t index = hashFunction(key);
        table[index] = value;
        used.set(index);
        size++;
    }

    bool is_collision(uint64_t key) const {
        std::size_t index = hashFunction(key);
        return used.test(index) && table[index] != 0;
    }

    bool is_collision(uint64_t key1, uint64_t key2) const {
        std::size_t val1 = hashFunction(key1);
        std::size_t val2 = hashFunction(key2);
        return (val1 == val2) && used.test(val1);
    }

    uint64_t get(uint64_t key) const {
        std::size_t index = hashFunction(key);
        return table[index];
    }

    bool contains(uint64_t key) const {
        std::size_t index = hashFunction(key);
        return used.test(index);
    }
};


// cursed but i don't care rlly
template<class T>
requires std::derived_from<T, Node>

class RefCounted : public T {
protected:
    ~RefCounted() = default;
private:
    std::atomic<std::size_t> refCount;
public:
    RefCounted() : refCount(1) {}

    void addRef() { refCount.fetch_add(1, std::memory_order_relaxed); }
    void release() {
        if (refCount.fetch_sub(1, std::memory_order_acq_rel) == 1) {
            delete this;
        }
    }

    T& get() { return *this; }
    T& acquire() {
        addRef();
        return static_cast<T&>(*this);
    }
};