#include "ga_solver.h"
#include <iostream>
#include <algorithm>
#include <memory>
#include <limits>

using namespace std;

GASolver::GASolver(
    const MWSATInstance &instance,
    double seed, size_t max_generations,
    size_t population_size,
    size_t tournament_size,
    double mutation_rate,
    double rho,
    size_t elites_size,
    CrossoverType crossover_type,
    size_t patience,
    double gamma,
    size_t max_resets)
    : instance(instance),
      seed(seed),
      max_generations(max_generations),
      population_size(population_size),
      tournament_size(tournament_size),
      mutation_rate(mutation_rate),
      rho(rho),
      elites_size(elites_size),
      crossover_type(crossover_type),
      patience(patience),
      gamma(gamma),
      rho_degradation(rho / max_resets),
      offspring_size(population_size - elites_size),
      rng(static_cast<unsigned int>(seed)),
      generation(0),
      best_fitness(-numeric_limits<double>::infinity()),
      stagnation_count(0)
{
}

void GASolver::solve()
{
    initialize_population();
    evaluate_population();

    while (!stopping_criterion_met())
    {
        generation++;
        select_elites();
        selection();
        crossover();
        mutation();
        evaluate_population();
    }

    print_solution();
}

bool GASolver::stopping_criterion_met()
{
    bool max_generation_reached = generation >= max_generations;

    const Individual &best = best_individual();
    const Individual &worst = worst_individual();

    bool all_equal = best.get_fitness() == worst.get_fitness();

    bool lost_patience = stagnation_count >= patience;

    return max_generation_reached || all_equal || lost_patience;
}

void GASolver::initialize_population()
{
    // Initialize population randomly

    uniform_int_distribution<int> distribution(0, 1);

    for (size_t i = 0; i < population_size; ++i)
    {
        vector<bool> chromosome(instance.get_n_variables());
        for (size_t j = 0; j < instance.get_n_variables(); ++j)
        {
            chromosome[j] = distribution(rng);
        }
        population.emplace_back(make_shared<const MWSATInstance>(instance), chromosome, rho);
    }

    generation = 0;
}

void GASolver::evaluate_population()
{
    add_elites();

    double current_best_fitness = best_individual().get_fitness();
    if (current_best_fitness > best_fitness)
    {
        best_fitness = current_best_fitness;
        stagnation_count = 0;
    }
    else
    {
        stagnation_count++;
    }

    // degrade rho if the best individual is not satisfied and the patience is lost
    if (stagnation_count == patience && rho != 0 && !best_individual().is_satisfied() && rho_degradation < numeric_limits<double>::infinity())
    {
        stagnation_count = 0;
        rho = max(0.0, rho - rho_degradation);
        for (Individual &individual : population)
        {
            individual.set_rho(rho);
        }
    }
}

void GASolver::add_elites()
{
    // Add elites to the population
    for (const Individual &elite : elites)
    {
        population.push_back(elite);
    }
}

void GASolver::sort_population()
{
    // Sort population by fitness
    sort(population.begin(), population.end(), [](const Individual &a, const Individual &b)
         { return a.get_fitness() > b.get_fitness(); });
}

void GASolver::selection()
{
    tournament_selection();
}

void GASolver::crossover()
{
    switch (crossover_type)
    {
    case CrossoverType::UNIFORM:
        uniform_crossover();
        break;
    case CrossoverType::ONE_POINT:
        n_point_crossover(1);
        break;
    case CrossoverType::TWO_POINT:
        n_point_crossover(2);
        break;
    }
}

void GASolver::mutation()
{
    uniform_real_distribution<double> dist(0.0, 1.0);

    for (Individual &individual : population)
    {
        vector<bool> chromosome = individual.get_chromosome();

        // Iterate over each gene in the chromosome
        for (size_t i = 0; i < chromosome.size(); ++i)
        {
            double scaled_mutation_rate = mutation_rate;
            if (individual.get_in_unsatisfied()[i])
            {
                float unsatisfied_ratio = static_cast<float>(individual.get_in_unsatisfied()[i]) / individual.get_max_in_unsatisfied();
                scaled_mutation_rate *= gamma * unsatisfied_ratio;
            }

            // Mutate the gene with probability equal to scaled_mutation_rate
            if (dist(rng) < scaled_mutation_rate)
            {
                chromosome[i] = !chromosome[i];
            }
        }

        individual.set_chromosome(chromosome);
    }
}

void GASolver::tournament_selection()
{
    vector<Individual> new_population;

    uniform_int_distribution<size_t> distribution(0, population.size() - 1);

    // Perform selection for each individual in the new population
    for (size_t i = 0; i < population_size; ++i)
    {
        vector<Individual> tournament(tournament_size);

        // Randomly select individuals for the tournament
        for (size_t j = 0; j < tournament_size; ++j)
        {
            size_t random_index = distribution(rng);
            tournament[j] = population[random_index];
        }

        // Find the best individual in the tournament based on fitness
        auto best_individual = *max_element(
            tournament.begin(),
            tournament.end(),
            [](const Individual &a, const Individual &b)
            {
                return a.get_fitness() < b.get_fitness();
            });

        // Add the best individual to the new population
        new_population.push_back(best_individual);
    }

    // Replace old population with the new one
    population = move(new_population);
}

void GASolver::print_population()
{
    cout << "Generation " << generation << ":" << endl;
    for (const Individual &individual : population)
    {
        individual.print();
    }
}

void GASolver::uniform_crossover()
{
    vector<Individual> new_population;

    uniform_real_distribution<double> distribution(0.0, 1.0);

    // Create just the offsprings (population - elites)
    while (new_population.size() < offspring_size)
    {
        // Select two parents randomly
        size_t parent1_idx = rng() % population.size();
        size_t parent2_idx = rng() % population.size();

        const Individual &parent1 = population[parent1_idx];
        const Individual &parent2 = population[parent2_idx];

        // Get chromosomes of parents
        const vector<bool> &chromosome1 = parent1.get_chromosome();
        const vector<bool> &chromosome2 = parent2.get_chromosome();

        // Create offspring chromosomes
        vector<bool> offspring1(chromosome1.size());
        vector<bool> offspring2(chromosome2.size());

        // Perform uniform crossover
        for (size_t j = 0; j < chromosome1.size(); ++j)
        {
            if (distribution(rng) < 0.5)
            {
                offspring1[j] = chromosome1[j];
                offspring2[j] = chromosome2[j];
            }
            else
            {
                offspring1[j] = chromosome2[j];
                offspring2[j] = chromosome1[j];
            }
        }

        // Add offsprings to the new population
        new_population.emplace_back(make_shared<const MWSATInstance>(instance), offspring1, rho);

        // Add the second offspring only if the new population is not full (odd case)
        if (new_population.size() < offspring_size)
        {
            new_population.emplace_back(make_shared<const MWSATInstance>(instance), offspring2, rho);
        }
    }

    // Replace the old population with the new one
    population = move(new_population);
}

void GASolver::n_point_crossover(size_t n_points)
{
    vector<Individual> new_population;

    // Uniform distribution for selecting parents
    uniform_int_distribution<size_t> parent_dist(0, population.size() - 1);

    // Random number generator for crossover points
    uniform_int_distribution<size_t> point_dist(0, population[0].get_chromosome().size() - 1);

    // Create just the offsprings (population - elites)
    while (new_population.size() < offspring_size)
    {
        // Select two parents randomly
        size_t parent1_idx = parent_dist(rng);
        size_t parent2_idx = parent_dist(rng);

        const Individual &parent1 = population[parent1_idx];
        const Individual &parent2 = population[parent2_idx];

        // Get chromosomes of parents
        const vector<bool> &chromosome1 = parent1.get_chromosome();
        const vector<bool> &chromosome2 = parent2.get_chromosome();

        // Create offspring chromosomes
        vector<bool> offspring1(chromosome1.size());
        vector<bool> offspring2(chromosome2.size());

        // Generate N unique crossover points and sort them
        vector<size_t> crossover_points;
        while (crossover_points.size() < n_points)
        {
            size_t point = point_dist(rng);
            if (find(crossover_points.begin(), crossover_points.end(), point) == crossover_points.end())
            {
                crossover_points.push_back(point);
            }
        }
        sort(crossover_points.begin(), crossover_points.end());

        // Perform N-point crossover
        bool swap = false;
        size_t last_point = 0;
        for (size_t point : crossover_points)
        {
            for (size_t j = last_point; j < point; ++j)
            {
                if (!swap)
                {
                    offspring1[j] = chromosome1[j];
                    offspring2[j] = chromosome2[j];
                }
                else
                {
                    offspring1[j] = chromosome2[j];
                    offspring2[j] = chromosome1[j];
                }
            }
            swap = !swap;
            last_point = point;
        }

        // Handle the remaining genes after the last crossover point
        for (size_t j = last_point; j < chromosome1.size(); ++j)
        {
            if (!swap)
            {
                offspring1[j] = chromosome1[j];
                offspring2[j] = chromosome2[j];
            }
            else
            {
                offspring1[j] = chromosome2[j];
                offspring2[j] = chromosome1[j];
            }
        }

        // Add offsprings to the new population
        new_population.emplace_back(make_shared<const MWSATInstance>(instance), offspring1, rho);

        // Add the second offspring only if the new population is not full (odd case)
        if (new_population.size() < offspring_size)
        {
            new_population.emplace_back(make_shared<const MWSATInstance>(instance), offspring2, rho);
        }
    }

    // Replace the old population with the new one
    population = move(new_population);
}

void GASolver::select_elites()
{
    // Do not sort the population if there are no elites
    if (elites_size == 0)
    {
        return;
    }

    // Sort the population by fitness and select the elites_size best
    sort_population();

    elites.clear();
    for (size_t i = 0; i < elites_size; ++i)
    {
        elites.push_back(population[i]);
    }
}

const Individual &GASolver::best_individual()
{
    auto best_it = max_element(
        population.begin(),
        population.end(),
        [](const Individual &a, const Individual &b)
        {
            return a.get_fitness() < b.get_fitness();
        });

    return *best_it;
}

const Individual &GASolver::worst_individual()
{
    auto worst_it = min_element(
        population.begin(),
        population.end(),
        [](const Individual &a, const Individual &b)
        {
            return a.get_fitness() < b.get_fitness();
        });

    return *worst_it;
}

void GASolver::print_solution()
{
    // output: [generations] [SAT(1)/UNSAT(0)] [weight sum] [variable assignment (number positive or negative)]

    const Individual &best = best_individual();

    cout << generation << " "
         << (best.is_satisfied()) << " "
         << best.get_sum_of_weights() << " ";

    for (int i = 1; static_cast<size_t>(i) <= instance.get_n_variables(); ++i)
    {
        cout << (best.get_chromosome()[i - 1] ? i : -i);
        if (static_cast<size_t>(i) < instance.get_n_variables())
        {
            cout << " ";
        }
    }
}
