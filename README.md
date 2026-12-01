# mlb_win_model
Samuel Stoner-Eby
December 12, 2025
Baseball Win Probability Model User Guide
Intro
I have always been a sports fan, and baseball was one of the sports that I have the earliest
memories of following, including fond memories of my favorite team the Philadelphia Phillies
winning the World Series when I was seven years old. As I got more interested in math and
statistics, baseball became interesting in a new light due to the power of statistics to explain the
sport, since the possible outcomes of each game situation are much more limited than any other
major sport. As a result, it is ripe for mathematical modeling, and hence my desire to create a
model.
This project is a C implementation of a baseball win probability model. It is a statistical model
based on a calculated rating for batting, pitching, and fielding, that uses coefficients determined
with a logistic regression, and then calculates a head-to-head winning probability using a
Sigmoid function. This probability includes home field advantage. In addition to the head-to-
head matchup prediction, the program can also perform Monte Carlo simulations of three-, five-
,
and seven-game playoff series between selected teams, and includes a Monte Carlo simulation of
the 2025 post season.
User Guide
The program prompts the user with a four-option menu:
Select 1 to find the winning percentage in a matchup
Select 2 to simulate a playoff series
Select 3 to simulate the 2025 MLB Playoffs
Select 0 to exit the program
The user then enters the number of the option they desire. If at any point they enter an invalid
input, they will be notified and returned to the main menu. If “1” is entered, the user will then be
prompted to enter the three-capital letter code of their desired home team then are prompted to
enter the code for their desired away team. The program will then output the winning percentage
of the home team.
If “2” is selected, the user will be prompted to enter the higher seed in the playoff matchup using
the same codes as above. They will then be prompted to enter the code for the lower seeded
team, and finally will be prompted to enter the length of the series. The program will then output
the probability of the higher seed winning based on a Monte Carlo simulation of the series.
If “3” is selected, the program will output the results of a Monte Carlo simulation of the 2025
postseason based on real-world seeding. It will give the percentage chance for each team in the
playoffs sorted in descending order.
