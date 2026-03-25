#include "individual.h"
#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

Individual::Individual(shared_ptr<const MWSATInstance> instance, const vector<bool> &chromosome, double rho)
    : instance(move(instance)), chromosome(chromosome), rho(rho)
{
    check_satisfaction();
    calculate_fitness();
}

void Individual::print() const
{
    cout << "(" << (satisfied ? "+" : "-") << ": " << fitness << " : " << sum_of_weights << ") ";
    for (bool gene : chromosome)
    {
        cout << gene;
    }
    cout << endl;
}

void Individual::calculate_fitness()
{
    sum_of_weights = 0;
    for (size_t i = 0; i < instance->get_n_variables(); ++i)
    {
        if (chromosome[i])
        {
            sum_of_weights += instance->get_weight(i);
        }
    }

    double weight_term = sum_of_weights / instance->get_total_sum_of_weights();
    double satisfaction_term = static_cast<double>(n_satisfied_clauses) / instance->get_n_clauses();
    fitness = rho * weight_term + (1 - rho) * satisfaction_term;
}

void Individual::check_satisfaction()
{
    in_unsatisfied = vector<size_t>(instance->get_n_clauses(), 0);
    max_in_unsatisfied = 0;
    n_satisfied_clauses = 0;
    for (size_t i = 0; i < instance->get_n_clauses(); ++i)
    {
        bool clause_satisfied = false;
        for (int literal : instance->get_clause(i))
        {
            int variable = abs(literal) - 1;
            bool value = literal > 0 ? chromosome[variable] : !chromosome[variable];
            if (value)
            {
                clause_satisfied = true;
                break;
            }
        }
        if (clause_satisfied)
        {
            ++n_satisfied_clauses;
        }
        else
        {
            for (int literal : instance->get_clause(i))
            {
                int variable = abs(literal) - 1;
                in_unsatisfied[variable]++;
                max_in_unsatisfied = max(max_in_unsatisfied, in_unsatisfied[variable]);
            }
        }
    }

    satisfied = n_satisfied_clauses == instance->get_n_clauses();
}

const vector<bool> &Individual::get_chromosome() const
{
    return chromosome;
}

double Individual::get_fitness() const
{
    return fitness;
}

bool Individual::is_satisfied() const
{
    return n_satisfied_clauses == instance->get_n_clauses();
}

size_t Individual::get_n_satisfied_clauses() const
{
    return n_satisfied_clauses;
}

void Individual::set_chromosome(const vector<bool> &chromosome)
{
    this->chromosome = chromosome;
    check_satisfaction();
    calculate_fitness();
}

double Individual::get_sum_of_weights() const
{
    return sum_of_weights;
}

const vector<size_t> &Individual::get_in_unsatisfied() const
{
    return in_unsatisfied;
}

size_t Individual::get_max_in_unsatisfied() const
{
    return max_in_unsatisfied;
}

void Individual::set_rho(double rho)
{
    this->rho = rho;
    calculate_fitness();
}