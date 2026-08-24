# Grasfull
# Graceful Graph Labeling Validation

This repository contains various C++ algorithms and approaches for exploring, generating, and validating **Graceful Labelings** in graphs. The project is structured into different modules based on the computational approach used to verify or discover graceful graphs.

## 📂 Repository Structure

The repository is divided into three main directories, each serving a specific analytical purpose:

### 1. `all_variations_of_labeling`
This directory contains exhaustive search implementations. The programs here are designed to iterate through and check **all possible labeling variations**. 
* Includes general algorithms that can process any given $n$.
* Includes specific, hardcoded optimizations for certain values of $n$ (e.g., $n=5$, $n=7$) to exhaustively validate all states.

### 2. `guess_check`
This folder focuses on partial state validation and vertex fixing. 
* The core algorithm allows you to **fix the labels of a specific subset of vertices**, and then systematically generate and check all possible labeling permutations for the remaining unfixed vertices to see if the resulting graph is graceful.
* It also contains specific subdirectories (like `fix1`) which represent distinct cases and scenarios where certain vertices were pre-fixed for testing.

### 3. `guesses`
This directory is dedicated to testing specific hypotheses and structured guesses regarding graceful labelings.
* Instead of brute-forcing all possibilities, the codes here represent **custom, optimized algorithms** tailored specifically to evaluate distinct structural guesses efficiently.

---

## 🛠️ Technologies Used
* **C++** (Core implementation for high-performance algorithm execution and memory management)