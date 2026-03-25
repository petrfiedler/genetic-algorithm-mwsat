#pragma once

#include <string>
#include <vector>

using namespace std;

class MWSATInstance
{
public:
    explicit MWSATInstance(const std::string &filename);
    void print_instance() const;
    size_t get_n_variables() const;
    size_t get_n_clauses() const;
    const vector<int> &get_clause(size_t i) const;
    double get_weight(size_t i) const;
    double get_total_sum_of_weights() const;

private:
    size_t n_variables;
    size_t n_clauses;
    vector<vector<int>> clauses;
    vector<double> weights;
    double total_sum_of_weights;

    void parse_instance(const std::string &filename);
};
