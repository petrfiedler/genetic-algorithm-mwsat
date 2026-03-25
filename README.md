# MWSAT Genetic Algorithm Solver

This repository contains a C++ implementation of a heuristic solver for the Maximum Weighted Satisfiability of Boolean Formulas (MWSAT) problem. The solver utilizes a Genetic Algorithm (GA) with a custom fitness function to maximize the sum of weights of variables evaluated to true (`1`), while satisfying the maximum number of clauses.

## Project Structure

- `src/`: C++ source code for the Genetic Algorithm solver.
- `makefile`: Build instructions to compile the solver binary.
- `data/`: Datasets and test MWSAT instances (`.mwcnf` files).
- `experiments.ipynb`: Jupyter Notebook containing the "white box" hyperparameter tuning phase using Optuna.
- `optuna_log.txt`: Optuna evaluation logs from parameter tuning runs.
- `figures/`: Analysis charts generated during hyperparameter exploration.
- `report.pdf` / `report.txt`: Project documentation and the final written report.
- `results.txt`: Logged results of the solver from black-box evaluations.
- `solvers/`: Backup or alternate versions of the solver implementation.

## Requirements

To build and run the solver, you will need:
- Standard C++ compiler supporting C++17 (e.g., GCC/Clang)
- `make`

For hyperparameter tuning or evaluating the Jupyter notebook:
- Python 3 with Jupyter, Pandas, Matplotlib, and Optuna.

## Building the Solver

Compile the project by running `make` in the repository root directory:

```bash
make
```

This commands builds all `.cpp` files in `src/` and produces the `solver` binary executable.

## Usage & Execution

The GA solver is highly customizable. To run the MWSAT solver on a specific instance, provide the required command-line arguments:

```bash
./solver --instance <instance_file.mwcnf> \
         --seed <seed> \
         --max_generations <max_generations> \
         --population_size <population_size> \
         --tournament_size <tournament_size> \
         --mutation_rate <mutation_rate> \
         --rho <rho> \
         --elites_size <elites_size> \
         --crossover <crossover_type> \
         --patience <patience> \
         --gamma <gamma> \
         --max_resets <max_resets>
```

### Parameters Overview:
- `--instance`: Path to the input `.mwcnf` configuration file.
- `--seed`: Floating point random seed for repeatable stochastic runs.
- `--max_generations`: Hard limit on the evolutionary generation count.
- `--population_size`: Number of individuals per generation.
- `--tournament_size`: Number of individuals participating in tournament selection.
- `--mutation_rate`: Base probability `[0.0, 1.0]` of flipping an allele (bit) during mutation.
- `--rho`: Balancing constant `[0.0, 1.0]` between satisfying clauses and variable weights in the fitness function.
- `--elites_size`: Number of top individuals surviving unmodified into the next generation.
- `--crossover`: Set explicitly to `uniform`, `one_point`, or `two_point`.
- `--patience`: Requisite generation iterations without best-fitness improvements until early termination or parameter reset.
- `--gamma` & `--max_resets`: Dynamic hyper-parameters for random-restarts and bounds scaling.

## Algorithm Details

Because restricting strictly to valid (satisfying) assignments restricts the GA from navigating efficiently across disjoint viable states, the solver accepts all assignments (both valid and invalid under the SAT formula formulation). 

The constraint violation is intrinsically encoded within the fitness assignment dynamically regulated through `rho` (`ρ`). For `ρ` nearer `1.0`, satisfying constraints takes heavy precedence over optimizing variable weights, ensuring the GA structurally converges towards valid spaces before scaling optimal weights.

## References

For complete statistical validation of algorithm reliability, convergence behaviors plotted against search spaces, and detailed discussion, review `report.pdf`.