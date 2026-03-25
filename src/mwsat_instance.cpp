#include "mwsat_instance.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

using namespace std;

MWSATInstance::MWSATInstance(const string &filename)
{
    parse_instance(filename);
}

void MWSATInstance::parse_instance(const string &filename)
{
    ifstream infile(filename);
    if (!infile)
    {
        throw runtime_error("Error opening input file: " + filename);
    }

    string line;
    bool weights_parsed = false;

    while (getline(infile, line))
    {
        // Skip empty lines or comments
        if (line.empty() || line[0] == 'c')
        {
            continue;
        }

        // Parse the problem definition line
        if (line[0] == 'p')
        {
            stringstream ss(line);
            string tmp;
            ss >> tmp >> tmp >> n_variables >> n_clauses;
            continue;
        }

        // Parse weights line
        if (!weights_parsed && line[0] == 'w')
        {
            stringstream ss(line.substr(2));
            double weight;
            total_sum_of_weights = 0;
            while (ss >> weight)
            {
                if (weight == 0)
                {
                    break;
                }
                total_sum_of_weights += weight;
                weights.push_back(weight);
            }

            weights_parsed = true;
            continue;
        }

        // Parse clauses
        stringstream ss(line);
        vector<int> clause;
        int literal;
        while (ss >> literal)
        {
            if (literal == 0)
            {
                break;
            }
            clause.push_back(literal);
        }
        clauses.push_back(clause);
    }

    infile.close();

    // Validate parsed data
    if (weights.size() != n_variables)
    {
        throw runtime_error("Mismatch between number of variables and weights in file: " + filename);
    }
    if (clauses.size() != n_clauses)
    {
        throw runtime_error("Mismatch between number of clauses and parsed clauses in file: " + filename);
    }
}

void MWSATInstance::print_instance() const
{
    cout << "Number of variables: " << n_variables << endl;
    cout << "Number of clauses: " << n_clauses << endl;
    cout << "Weights: ";
    for (double weight : weights)
    {
        cout << weight << " ";
    }
    cout << endl;
    cout << "Clauses:" << endl;
    for (const vector<int> &clause : clauses)
    {
        for (int literal : clause)
        {
            cout << literal << " ";
        }
        cout << endl;
    }
}

size_t MWSATInstance::get_n_variables() const
{
    return n_variables;
}

size_t MWSATInstance::get_n_clauses() const
{
    return n_clauses;
}

const vector<int> &MWSATInstance::get_clause(size_t i) const
{
    return clauses[i];
}

double MWSATInstance::get_weight(size_t i) const
{
    return weights[i];
}

double MWSATInstance::get_total_sum_of_weights() const
{
    return total_sum_of_weights;
}