#include "node.h"
#include <cstdint>

class SparseMatrixNode : public Node {
private:
    std::size_t rows;
    std::size_t cols;
    std::vector<std::tuple<std::size_t, std::size_t, double>> data; // Store non-zero elements as (row, col, value)
public:
    SparseMatrixNode(size_t r, size_t c) : rows(r), cols(c) {}
    SparseMatrixNode(double* p, size_t r, size_t c) {
        for(int i = 0;i < r;i++)
        {
            for(int j = 0;j < c;j++)
            {
                if(p[i * c + j] != 0)
                    data.emplace_back(r, c, p[i * c + j]);
            }
        }
    }

    void insert(std::size_t row, std::size_t col, double value) {
        if (value != 0.0) {
            data.emplace_back(row, col, value);
        }
    }

    NodeType getType() const override {
        return NodeType::Matrix;
    }

    NodeInfo getInfo() const override {
        NodeInfo info;
        info.size = data.size();
        info.capacity = rows * cols;
        info.type = std::type_index(typeid(double));
        info.otherInfo = nullptr; 
        return info;
    }

    double operator[] (size_t x, size_t y) {
        for(auto tuple : data)
        {
            if(std::get<0>(tuple) == x && std::get<1>(tuple) == y)
                return std::get<2>(tuple);
        }
        return 0.0;
    }
};