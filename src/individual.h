#pragma once

#include "mwsat_instance.h"
#include <vector>
#include <memory>

using namespace std;

class Individual
{
public:
    Individual()
        : instance(nullptr), rho(1), fitness(0), n_satisfied_clauses(0), satisfied(false) {}
    explicit Individual(shared_ptr<const MWSATInstance> instance, const vector<bool> &chromosome, double rho);
    void print() const;
    const vector<bool> &get_chromosome() const;
    double get_fitness() const;
    size_t get_n_satisfied_clauses() const;
    bool is_satisfied() const;
    void set_chromosome(const vector<bool> &chromosome);
    double get_sum_of_weights() const;
    const vector<size_t> &get_in_unsatisfied() const;
    size_t get_max_in_unsatisfied() const;
    void set_rho(double rho);

private:
    shared_ptr<const MWSATInstance> instance;
    vector<bool> chromosome;
    double rho;

    double fitness;
    double sum_of_weights;
    size_t n_satisfied_clauses;
    bool satisfied;
    vector<size_t> in_unsatisfied;
    size_t max_in_unsatisfied;

    void calculate_fitness();
    void check_satisfaction();
};
