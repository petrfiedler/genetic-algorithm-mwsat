#pragma once

#include "mwsat_instance.h"
#include "individual.h"
#include "types.h"
#include <random>
#include <vector>

using namespace std;

class GASolver
{
public:
    explicit GASolver(
        const MWSATInstance &instance,
        double seed,
        size_t max_generations,
        size_t population_size,
        size_t tournament_size,
        double mutation_rate,
        double rho,
        size_t elites_size,
        CrossoverType crossover_type,
        size_t patience,
        double gamma,
        size_t max_resets);
    void solve();

private:
    const MWSATInstance &instance;
    double seed;
    size_t max_generations;
    size_t population_size;
    size_t tournament_size;
    double mutation_rate;
    double rho;
    size_t elites_size;
    CrossoverType crossover_type;
    size_t patience;
    double gamma;

    double rho_degradation;
    size_t offspring_size;
    mt19937 rng;
    size_t generation;
    double best_fitness;
    double stagnation_count;
    vector<Individual> population;
    vector<Individual> elites;

    void initialize_population();
    void evaluate_population();
    void sort_population();
    void selection();
    void crossover();
    void mutation();
    void tournament_selection();
    void print_population();
    void uniform_crossover();
    void n_point_crossover(size_t n_points);
    void select_elites();
    void add_elites();
    bool stopping_criterion_met();
    const Individual &best_individual();
    const Individual &worst_individual();
    void print_solution();
};