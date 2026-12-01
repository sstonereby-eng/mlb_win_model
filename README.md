# MLB Win Probability Model (`mlb_win_model`)

**Author:** Samuel Stoner-Eby  
**Date:** December 12, 2025

## Introduction

I have always been a sports fan, and baseball is one of the earliest sports I remember following—including fond memories of my favorite team, the Philadelphia Phillies, winning the World Series when I was seven years old. As I became more interested in math and statistics, baseball took on a new appeal. Because the possible outcomes of each game situation are more constrained than in other major sports, baseball is uniquely suited for mathematical modeling.

This project is a **C implementation** of a baseball win probability model. It calculates team ratings for **batting, pitching, and fielding**, applies coefficients determined via **logistic regression**, and computes head-to-head win probabilities (including home-field advantage) using a **sigmoid function**.

### Key Features
* **Head-to-Head Win Probability:** Predicts the home team's winning percentage for any matchup.
* **Playoff Series Simulation:** Runs Monte Carlo simulations for 3-, 5-, and 7-game playoff series.
* **2025 Postseason Simulation:** Simulates the entire 2025 MLB postseason using real-world seeding.

---

## User Guide

When you run the program, you will be prompted with a four-option menu:

```text
Select 1 to find the winning percentage in a matchup
Select 2 to simulate a playoff series
Select 3 to simulate the 2025 MLB Playoffs
Select 0 to exit the program
```

Enter the number corresponding to the option you want:

### `1` — Head-to-Head Matchup
1. Enter the three-letter uppercase team code for the **home team** (e.g., `PHI`).
2. Enter the three-letter uppercase team code for the **away team**.
3. **Output:** The winning percentage of the home team.

### `2` — Playoff Series Simulation
1. Enter the three-letter uppercase code for the **higher-seeded team**.
2. Enter the three-letter uppercase code for the **lower-seeded team**.
3. Enter the **length of the series** (`3`, `5`, or `7`).
4. **Output:** The probability of the higher seed winning the series, based on a Monte Carlo simulation.

### `3` — 2025 MLB Postseason Simulation
* Runs a Monte Carlo simulation of the 2025 MLB postseason using real-world seeding.
* **Output:** Each playoff team's championship probability, sorted in descending order.

### `0` — Exit
* Exits the program.

> [!NOTE]
> If you enter an invalid input at any point, the program will notify you and return you to the main menu.
