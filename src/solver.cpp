#include <iostream>
#include "mwsat_instance.h"
#include "ga_solver.h"
#include "cli_parser.h"
#include "types.h"

using namespace std;

int main(int argc, char *argv[])
{
    // Parse command-line arguments
    string error_msg = "Usage: ./solver --instance <instance_filename> --seed <seed> --max_generations <max_generations> --population_size <population_size> --tournament_size <tournament_size> --mutation_rate <mutation_rate> --rho <rho> --elites_size <elites_size> --crossover <crossover_type> --patience <patience>";
    CLIParser parser(argc, argv, error_msg);

    // Load required parameters
    string instance_filename = parser.get_string("--instance");
    double seed = parser.get_double("--seed");
    size_t max_generations = parser.get_size_t("--max_generations");
    size_t population_size = parser.get_size_t("--population_size");
    size_t tournament_size = parser.get_size_t("--tournament_size");
    double mutation_rate = parser.get_double("--mutation_rate");
    double rho = parser.get_double("--rho");
    size_t elites_size = parser.get_size_t("--elites_size");
    size_t patience = parser.get_size_t("--patience");
    double gamma = parser.get_double("--gamma");
    size_t max_resets = parser.get_size_t("--max_resets");

    // Parse crossover type
    string crossover_type_str = parser.get_string("--crossover");
    CrossoverType crossover_type;
    if (crossover_type_str == "uniform")
    {
        crossover_type = UNIFORM;
    }
    else if (crossover_type_str == "one_point")
    {
        crossover_type = ONE_POINT;
    }
    else if (crossover_type_str == "two_point")
    {
        crossover_type = TWO_POINT;
    }
    else
    {
        throw invalid_argument("Invalid crossover type: " + crossover_type_str + ". Must be one of 'uniform', 'one_point', or 'two_point'.");
    }

    // Check input
    if (tournament_size > population_size)
    {
        throw invalid_argument("Tournament size must be less than or equal to population size.");
    }

    if (elites_size > population_size)
    {
        throw invalid_argument("Elites size must be less than or equal to population size.");
    }

    if (mutation_rate < 0.0 || mutation_rate > 1.0)
    {
        throw invalid_argument("Mutation rate must be in the range [0, 1].");
    }

    // Initialize MWSAT instance
    MWSATInstance instance(instance_filename);

    // Initialize GASolver
    GASolver solver(
        instance,
        seed,
        max_generations,
        population_size,
        tournament_size,
        mutation_rate,
        rho,
        elites_size,
        crossover_type,
        patience,
        gamma,
        max_resets);

    // Run the solver
    solver.solve();

    return 0;
}
