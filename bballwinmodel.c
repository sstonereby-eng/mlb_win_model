// ECEN 1310 Final Project -- Baseball Win Predictor
// Samuel Stoner-Eby

//This project uses a logistic model, generated from representative batting, fielding, and pitching stats to generate probabillity of wins in baseball matchups. The win probabillity is based on the delta between the offensive, defensive, and pitching rating for each team, generated as standardized average z scores of the chosen statistics. This is shown in the excel file. The C implementation applies the model to a win probability equation and then uses Monte Carlo methods of repeted smapling to predict series and the entire playoffs. This is a standard teqnique of sports modeling.

//The c implementation focuses on creating a simple user interface that allows users to generate their own single game and playoff matchups, along with a simulation of the 2025 playoffs.

//The menu() function is what the user interacts with, and it reads stdin to determine user inputs and respond accordingly. The first important function is the parseCSV() function, which reads in the data I have stored in the ratings.csv file which contains the team names and abbreviations, along with the ratings i generated. It converts the csv to structs for each team, stored in the team_list array. This function uses file reading teqniques we studied in class.

//The central utility functions of the program are the winProbability() and getTeamById() functions. The winProbability() function, which contains the statistical model that generates the probability of a single head-to-head matchup, which is then used in series simulations. It returns the probability of the matchup in terms of the likelihood of the home team winning. theGetTeamById() function returns a pointer to a team struct from the three-letter team abbreviations and allows me to quickly acces structs based on input and also within cuntions.

//Finallly the last section of functions are the simulateSeries() and monteCarlo() functions. The simulateSeries() functions use the win probability generator and a generated random number to simulate multi game series. To make the predictions more robust, i repeatedly run the simulations using Monte Carlo methods. I used both of these functions extensively in the simulation for the playoffs.

//Other misc functions are described below

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <math.h>
#include <time.h>

/**********************************************************************
 * API
 *********************************************************************/

typedef struct _team team;

//function to generate new struct, called in parseCSV
team * newTeam(char *id, char *name, double ortg, double drtg, double prtg);

double winProbability(team *htm, team *atm);

int parseCSV(const char* file);

//function that can print out meaningful values from the structs
int printSummary(team *tm);

//Function to clean input values due to issues with spaces, carrige returns, and new line charachters in user inputs
void cleanInput(char *str);

//sorting function used by playoff simulation to sort teams in terms of how likely they are to win the world series
int compareWsWins(const void *a, const void *b);

int menu();

team *getTeamById(const char *id);

//simulation functions for each possible length of series, and corresponding functions to repeatedly sample them 
int simulateSeries3(double prob);

int simulateSeries5(double probh,double proba);

int simulateSeries7(double probh,double proba);

double monteCarlo3(double prob, int trials);

double monteCarlo5(double probh, double proba, int trials);

double monteCarlo7(double probh, double proba, int trials);

team * simulatePlayoffs();

int monteCarloPlayoffs(int trials);

/**********************************************************************
 * Application
 *********************************************************************/
//Global variables that are used to strore the array of team structs and the number of team structs there are, along with test structs
team **team_list = NULL; 
int team_count = 0;      
team *nyn = NULL;
team *bos = NULL;

//testing functions used in development to verify functionality
void testNewteam(void){ 
    nyn = newTeam("NYN", "New York Yankees", 1.750001903, 0.599141992, 0.709275093);
    bos = newTeam("BOS", "Boston Red Sox", 0.908832834, -0.062872714, 0.052954314);
}

void testWinProbability(void){
    double p;
    p = winProbability(nyn,bos);
    printf("Yankees win at home with probability: %f\n", p);
    p = winProbability(bos,nyn);
    printf("Red Sox win at home with probability: %f\n", p);
}

void testParseCSV(void){
    int x;
    x = parseCSV("ratings.csv");
    printf("parseCSV returned: %d\n", x);
}

void testPrintSummary(void){
    printSummary(nyn);
    printSummary(bos);
}

void testMenu(void){
    menu();
}

void testSimulate3(){
    double p = 0.587854;
    int r;

    srand(time(NULL));
    r = simulateSeries3(p);
    if(r == 1) printf("Yankees Win\n");
    else if(!r) printf("Red Sox Win\n");
    else printf("Error\n");
}

void testSimulate5(){
    double probh = winProbability(getTeamById("NYA"),getTeamById("BOS"));
    double proba = 1.0 - winProbability(getTeamById("BOS"),getTeamById("NYA"));
    int r;

    srand(time(NULL));
    r = simulateSeries5(probh,proba);
    if(r == 1) printf("Yankees Win\n");
    else if(!r) printf("Red Sox Win\n");
    else printf("Error\n");
}

void testSimulate7(){
    double probh = winProbability(getTeamById("NYA"),getTeamById("BOS"));
    double proba = 1.0 - winProbability(getTeamById("BOS"),getTeamById("NYA"));
    int r;

    srand(time(NULL));
    r = simulateSeries7(probh,proba);
    if(r == 1) printf("Yankees Win\n");
    else if(!r) printf("Red Sox Win\n");
    else printf("Error\n");
}

void testMonteCarlo(){
    double p = 0.587854;
    double r, r1, r2, r3, r4;

    srand(time(NULL));

    printf("Yankees win with probability: %f\n",p);
    
    r = monteCarlo3(p,10);
    printf("Monte Carlo simulation 10 trials, Yankees win series: %f\n",r);

    r1 = monteCarlo3(p,100);
    printf("Monte Carlo simulation 100 trials, Yankees win series: %f\n",r1);

    r2 = monteCarlo3(p,1000);
    printf("Monte Carlo simulation 1000 trials, Yankees win series: %f\n",r2);

    r3 = monteCarlo3(p,10000);
    printf("Monte Carlo simulation 100000 trials, Yankees win series: %f\n",r3);

    r4 = monteCarlo3(p,100000);
    printf("Monte Carlo simulation 1000000 trials, Yankees win series: %f\n",r4);

}

void testMonteCarlo5(){
    double probh = winProbability(getTeamById("NYA"),getTeamById("BOS"));
    double proba = 1.0 - winProbability(getTeamById("BOS"),getTeamById("NYA"));    
    double r, r1, r2, r3, r4;

    srand(time(NULL));

    printf("Yankees win at home with probability: %f\n",probh);
    printf("Yankees win away with probability: %f\n",proba);

    
    r = monteCarlo5(probh,proba,10);
    printf("Monte Carlo simulation 10 trials, Yankees win series: %f\n",r);

    r1 = monteCarlo5(probh,proba,100);
    printf("Monte Carlo simulation 100 trials, Yankees win series: %f\n",r1);

    r2 = monteCarlo5(probh,proba,1000);
    printf("Monte Carlo simulation 1000 trials, Yankees win series: %f\n",r2);

    r3 = monteCarlo5(probh,proba,10000);
    printf("Monte Carlo simulation 100000 trials, Yankees win series: %f\n",r3);

    r4 = monteCarlo5(probh,proba,100000);
    printf("Monte Carlo simulation 1000000 trials, Yankees win series: %f\n",r4);

}

void testMonteCarlo7(){
    double probh = winProbability(getTeamById("NYA"),getTeamById("BOS"));
    double proba = 1.0 - winProbability(getTeamById("BOS"),getTeamById("NYA"));    
    double r, r1, r2, r3, r4;

    srand(time(NULL));

    printf("Yankees win at home with probability: %f\n",probh);
    printf("Yankees win away with probability: %f\n",proba);

    
    r = monteCarlo7(probh,proba,10);
    printf("Monte Carlo simulation 10 trials, Yankees win series: %f\n",r);

    r1 = monteCarlo7(probh,proba,100);
    printf("Monte Carlo simulation 100 trials, Yankees win series: %f\n",r1);

    r2 = monteCarlo7(probh,proba,1000);
    printf("Monte Carlo simulation 1000 trials, Yankees win series: %f\n",r2);

    r3 = monteCarlo7(probh,proba,10000);
    printf("Monte Carlo simulation 100000 trials, Yankees win series: %f\n",r3);

    r4 = monteCarlo7(probh,proba,100000);
    printf("Monte Carlo simulation 1000000 trials, Yankees win series: %f\n",r4);

}

int main(){
    // testNewteam();
    // testPrintSummary();
    // testWinProbability();
    // testParseCSV();
    // testMonteCarlo();
    // testMonteCarlo5();
    // testMonteCarlo7();
    // testSimulate3();
    // testSimulate5();
    // testSimulate7();
    // testMenu();

    parseCSV("ratings.csv");
    menu();
}

/**********************************************************************
 * Library implementation
 *********************************************************************/
typedef struct _team{
    char id[24];
    char name[24]; 
    double ortg;
    double drtg;
    double prtg;
    int po_seed;
    int wins;
    int ws_wins;
}team;

void cleanInput(char *str) {
    if (str == NULL) return;
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r' || str[len - 1] == ' ')) {
        str[--len] = '\0';
    }
}

int compareWsWins(const void *a, const void *b) {
    const team *teamA = *(const team **)a;
    const team *teamB = *(const team **)b;
    return (teamB->ws_wins - teamA->ws_wins);
}

int menu(){
    char input[100];
    char htm[100];
    char atm[100];
    char hsd[100];
    char lsd[100];
    char slen[100];
    
    double p;
    
    printf("\nWelcome to the Main Menu:\n");
    printf("Select 1 to find the winning percentage in a matchup\n");
    printf("Select 2 to simulate a playoff series\n");
    printf("Select 3 to simulate the 2025 MLB Playoffs\n");
    printf("Select 0 to exit the program\n"); 
    
    if (fgets(input, sizeof(input), stdin) == NULL) return 0;
    cleanInput(input); 

    if(strcmp(input, "1") == 0){
        printf("Enter the 3 letter ID for the home team: \n");
        fgets(htm, sizeof(htm), stdin);
        cleanInput(htm); 
        
        printf("Enter the 3 letter ID for the away team: \n");
        fgets(atm, sizeof(atm), stdin);
        cleanInput(atm); 
    
        team *t1 = getTeamById(htm);
        team *t2 = getTeamById(atm);

        if(t1 && t2) {
            p = winProbability(t1, t2);
            printf("%s beats %s at home with probability: %f\n", t1->name, t2->name, p);
        } else {
            printf("Error: Invalid Team ID entered.\n");
        }

        menu();
    }else if(strcmp(input, "2") == 0){
        printf("Enter the 3 letter ID of the higher seed: \n");
        fgets(hsd, sizeof(hsd), stdin);
        cleanInput(hsd); 

        printf("Enter the 3 letter ID of the lower seed: \n");
        fgets(lsd, sizeof(lsd), stdin);
        cleanInput(lsd); 

        printf("Enter the length of the series, 3, 5, or 7 games: \n");
        fgets(slen, sizeof(slen), stdin);
        cleanInput(slen); 
        
        team *th = getTeamById(hsd);
        team *tl = getTeamById(lsd);

        if(th && tl){
            double r;
            double probh = winProbability(th, tl);
            double proba = 1.0 - winProbability(tl, th);

            if(strcmp(slen, "3") == 0){
                r = monteCarlo3(probh, 10000);
                printf("Monte Carlo simulation 10000 trials, %s win series over %s: %f\n", th->name, tl->name, r);
            }else if(strcmp(slen, "5") == 0){
                r = monteCarlo5(probh, proba, 10000);
                printf("Monte Carlo simulation 10000 trials, %s win series over %s: %f\n", th->name, tl->name, r);
            }else if(strcmp(slen, "7") == 0){
                r = monteCarlo7(probh, proba, 10000);
                printf("Monte Carlo simulation 10000 trials, %s win series over %s: %f\n", th->name, tl->name, r);
            }else{
                printf("Invalid series length. Please enter 3, 5, or 7.\n");
            }
        } else {
             printf("Error: Invalid Team ID entered.\n");
        }
        menu();
    }else if(strcmp(input, "3") == 0){
        int x;
        
        x = monteCarloPlayoffs(100000);

        if(x == 1) menu();
        else exit(0);
    }else if(strcmp(input, "0") == 0){
        printf("Exiting program. Have a nice day!\n");
        exit(0);
    }
    else{
        printf("Invalid Input. Please enter 1, 2, 3, or 0.\n");
        menu();
    }
    
    return 0;
}

team *getTeamById(const char *id) {
    if (id == NULL) return NULL;

    for (int i = 0; i < team_count; i++) {
        team *current_team = team_list[i];
        if (strcmp(current_team->id, id) == 0) {
            return current_team;
        }
    }
    return NULL;
}

team * newTeam(char *id, char *name, double ortg, double drtg, double prtg){
    if(id == NULL || name == NULL || isnan(ortg) != 0 || isnan(drtg) != 0 || isnan(prtg) != 0) return NULL;
    
    team *newTeam;

    if ((newTeam = (team *) malloc(sizeof(team))) == NULL)
        return NULL;

    strncpy(newTeam->id, id, sizeof(newTeam->id) - 1);
    newTeam->id[sizeof(newTeam->id) - 1] = '\0'; 
    strncpy(newTeam->name, name, sizeof(newTeam->name) - 1);
    newTeam->name[sizeof(newTeam->name) - 1] = '\0';
    newTeam->ortg = ortg;
    newTeam->drtg = drtg;
    newTeam->prtg = prtg;
    newTeam->ws_wins = 0;

    // printSummary(newTeam);

    return newTeam;
}


/*Prints out a one line summary of the team (similar to the first line on the wikipedia page for any team) that includes all the info contained in the structure. Returns 0 if successful or -1 if input is malformed. */
int printSummary(team *tm){
    if (tm == NULL){
        printf("Error: team is null\n");
        return -1;
    }

    printf("ID: %.24s\n", tm->id);
    printf("Team: %.24s\n", tm->name);
    printf("Offensive Rating: %f\n",tm->ortg);
    printf("Defensive Rating: %f\n",tm->drtg);
    printf("Pitching Rating: %f\n",tm->prtg);
    printf("\n");

    return 0;
}

double winProbability(team *htm, team *atm){
    if (htm == NULL || atm == NULL) return -1;

    double z, p;
    double b0, b1, b2, b3;

    b0 = 0.175341798;
    b1 = 0.077888112;
    b2 = -0.014280127;
    b3 = 0.18846677;

    // printf("Head to Head Win regression model:\n z = %f + %f * ofennsive rating delta + %f * defensive rating delta + %f * pitching rating delta\n", b0,b1,b2,b3);
    // printf("Probability model: p = 1 / (1 + e^ -z)\n");

    z = b0 + (b1*(htm->ortg - atm->ortg)) + (b2*(htm->drtg - atm->drtg)) + (b3*(htm->prtg - atm->prtg));

    p = 1 / (1 + exp(-z));

    
    return p;
}

// Assuming your struct and newTeam prototype are defined:
// team * newTeam(char *id, char *name, double ortg, double drtg, double prtg);

int parseCSV(const char *filename) {
    FILE *filePointer = fopen(filename, "r");
    if (filePointer == NULL) {
        return -1;
    }

    char line[1024];

    if (fgets(line, sizeof(line), filePointer) == NULL) {
        fclose(filePointer);
        return 0; 
    }

    while (fgets(line, sizeof(line), filePointer) != NULL) {
        line[strcspn(line, "\r\n")] = 0;

        char *current_pos = line;
        
        char *id_str   = strsep(&current_pos, ",");
        char *name_str = strsep(&current_pos, ",");
        char *ortg_str = strsep(&current_pos, ",");
        char *drtg_str = strsep(&current_pos, ",");
        char *prtg_str = strsep(&current_pos, ",");

        if (prtg_str == NULL) {
            continue; 
        }

        double ortg_val = atof(ortg_str);
        double drtg_val = atof(drtg_str);
        double prtg_val = atof(prtg_str);

        team *new_record = newTeam(id_str, name_str, ortg_val, drtg_val, prtg_val);

        if (new_record != NULL) {
            team_count++;

            team **temp = realloc(team_list, team_count * sizeof(team *));
            
            if (temp == NULL) {
                return -1; 
            }
            team_list = temp; 
            team_list[team_count - 1] = new_record;
        }
    }
    fclose(filePointer);
    return 0;
}

int simulateSeries3(double prob){
    int hsd = 0;
    int lsd = 0;

    for(int i = 0; i<3;i++){        
        // printf("High Seed: %d\n", hsd);
        // printf("Low Seed: %d\n", lsd);
        
        if(hsd == 2) return 1;
        if(lsd == 2) return 0;
        
        double random_val = (double)rand() / RAND_MAX; 
        // printf("random_val: %f\n",random_val);
        
        if(random_val > prob) lsd++;
        else hsd ++;
    }
    return -1;
}

int simulateSeries5(double probh,double proba){
    int hsd = 0;
    int lsd = 0;

    for(int i = 0; i<5;i++){        
        // printf("High Seed: %d\n", hsd);
        // printf("Low Seed: %d\n", lsd);
        
        if(hsd == 3) return 1;
        if(lsd == 3) return 0;
        
        double random_val = (double)rand() / RAND_MAX; 
        // printf("random_val: %f\n",random_val);
        if(i < 2){
            if(random_val > probh) lsd++;
            else hsd ++;
        }else if(i <4){
            if(random_val > proba) lsd++;
            else hsd ++;
        } else {
            if(random_val > probh) lsd++;
            else hsd ++;
        }
    }
    return -1;
}

int simulateSeries7(double probh,double proba){
    int hsd = 0;
    int lsd = 0;

    for(int i = 0; i<7;i++){        
        // printf("High Seed: %d\n", hsd);
        // printf("Low Seed: %d\n", lsd);
        
        if(hsd == 4) return 1;
        if(lsd == 4) return 0;
        
        double random_val = (double)rand() / RAND_MAX; 
        // printf("random_val: %f\n",random_val);
        if(i < 2){
            if(random_val > probh) lsd++;
            else hsd ++;
        }else if(i < 5 ){
            if(random_val > proba) lsd++;
            else hsd ++;
        } else {
            if(random_val > probh) lsd++;
            else hsd ++;
        }
    }
    return -1;
}

double monteCarlo3(double prob, int trials){
    int count = 0;
    double rate;
    
    for(int i = 0; i < trials; i++){
        if(simulateSeries3(prob)) count ++;
    }
    
    rate = (double)count/trials;

    return rate;
}

double monteCarlo5(double probh, double proba, int trials){
    int count = 0;
    double rate;
    
    for(int i = 0; i < trials; i++){
        if(simulateSeries5(probh, proba)) count ++;
    }
    
    rate = (double)count/trials;

    return rate;
}

double monteCarlo7(double probh, double proba, int trials){
    int count = 0;
    double rate;
    
    for(int i = 0; i < trials; i++){
        if(simulateSeries7(probh, proba)) count ++;
    }
    
    rate = (double)count/trials;

    return rate;
}

team * simulatePlayoffs(){
    getTeamById("TOR")->po_seed = 1;
    getTeamById("SEA")->po_seed = 2;
    getTeamById("CLE")->po_seed = 3;
    getTeamById("NYA")->po_seed = 4;
    getTeamById("BOS")->po_seed = 5;
    getTeamById("DET")->po_seed = 6;

    getTeamById("MIL")->po_seed = 1;
    getTeamById("PHI")->po_seed = 2;
    getTeamById("LAN")->po_seed = 3;
    getTeamById("CHA")->po_seed = 4;
    getTeamById("SDN")->po_seed = 5;
    getTeamById("CIN")->po_seed = 6;

    getTeamById("TOR")->wins = 94;
    getTeamById("SEA")->wins = 90;
    getTeamById("CLE")->wins = 88;
    getTeamById("NYA")->wins = 94;
    getTeamById("BOS")->wins = 89;
    getTeamById("DET")->wins = 87;

    getTeamById("MIL")->wins = 97;
    getTeamById("PHI")->wins = 96;
    getTeamById("LAN")->wins = 93;
    getTeamById("CHA")->wins = 90;
    getTeamById("SDN")->wins = 90;
    getTeamById("CIN")->wins = 83;
    
    team *al_wc_w_1 = NULL;
    team *al_wc_w_2 = NULL;
    team *nl_wc_w_1 = NULL;
    team *nl_wc_w_2 = NULL;
    team *al_ds_w_1 = NULL;
    team *al_ds_w_2 = NULL;
    team *nl_ds_w_1 = NULL;
    team *nl_ds_w_2 = NULL;
    team *al_cs_w_1 = NULL;
    team *nl_cs_w_1 = NULL;
    team *ws_w = NULL;
    
    //AL wild card round
    double r0 = simulateSeries3(winProbability(getTeamById("CLE"),getTeamById("DET")));
    if (r0 > 0.5){
        al_wc_w_1 = getTeamById("CLE");
    } else if (r0 < 0.5){
         al_wc_w_1 = getTeamById("DET");
    }else return NULL;

    double r1 = simulateSeries3(winProbability(getTeamById("NYA"),getTeamById("BOS")));
    if (r1 > 0.5){
         al_wc_w_2 = getTeamById("NYA");
    } else if (r1 < 0.5){
         al_wc_w_2 = getTeamById("BOS");
    }else return NULL;

    //NL wild card round
    double r2 = simulateSeries3(winProbability(getTeamById("LAN"),getTeamById("CIN")));
    if (r2 > 0.5){
         nl_wc_w_1 = getTeamById("LAN");
    } else if (r2 < 0.5){
         nl_wc_w_1 = getTeamById("CIN");
    }else return NULL;

    double r3 = simulateSeries3(winProbability(getTeamById("CHA"),getTeamById("SDN")));
    if (r3 > 0.5){
         nl_wc_w_2 = getTeamById("CHA");
    } else if (r3 < 0.5){
         nl_wc_w_2 = getTeamById("SDN");
    }else return NULL;

    //ALDS
    double r4 = simulateSeries5(winProbability(getTeamById("SEA"), al_wc_w_1),1.0 - winProbability(al_wc_w_1, getTeamById("SEA")));
    if (r4 > 0.5){
         al_ds_w_1 = getTeamById("SEA");
    } else if (r4 < 0.5){
         al_ds_w_1 = al_wc_w_1;
    }else return NULL;

    double r5 = simulateSeries5(winProbability(getTeamById("TOR"), al_wc_w_2),1.0 - winProbability(al_wc_w_2, getTeamById("TOR")));
    if (r5 > 0.5){
         al_ds_w_2 = getTeamById("TOR");
    } else if (r5 < 0.5){
         al_ds_w_2 = al_wc_w_2;
    }else return NULL;

    //NLDS
    double r6 = simulateSeries5(winProbability(getTeamById("PHI"), nl_wc_w_1),1.0 - winProbability(nl_wc_w_1, getTeamById("PHI")));
    if (r6 > 0.5){
         nl_ds_w_1 = getTeamById("PHI");
    } else if (r6 < 0.5){
         nl_ds_w_1 = nl_wc_w_1;
    }else return NULL;

    double r7 = simulateSeries5(winProbability(getTeamById("MIL"), nl_wc_w_2),1.0 - winProbability(nl_wc_w_2, getTeamById("MIL")));
    if (r7 > 0.5){
         nl_ds_w_2 = getTeamById("MIL");
    } else if (r7 < 0.5){
         nl_ds_w_2 = nl_wc_w_2;
    }else return NULL;
    
    //ALCS
    if(al_ds_w_1->po_seed < al_ds_w_2->po_seed){
        double r8 = simulateSeries7(winProbability(al_ds_w_1, al_ds_w_2),1.0 - winProbability(al_ds_w_2, al_ds_w_1));
        if (r8 > 0.5){
             al_cs_w_1 = al_ds_w_1;
        } else if (r8 < 0.5){
             al_cs_w_1 = al_ds_w_2;
        }else return NULL;
    }else{
        double r8 = simulateSeries7(winProbability(al_ds_w_2, al_ds_w_1),1.0 - winProbability(al_ds_w_1, al_ds_w_2));
        if (r8 > 0.5){
             al_cs_w_1 = al_ds_w_2;
        } else if (r8 < 0.5){
             al_cs_w_1 = al_ds_w_1;
        }else return NULL;
    }

    //NLCS
    if(nl_ds_w_1->po_seed < nl_ds_w_2->po_seed){
        double r9 = simulateSeries7(winProbability(nl_ds_w_1, nl_ds_w_2),1.0 - winProbability(nl_ds_w_2, nl_ds_w_1));
        if (r9 > 0.5){
             nl_cs_w_1 = nl_ds_w_1;
        } else if (r9 < 0.5){
             nl_cs_w_1 = nl_ds_w_2;
        }else return NULL;
    }else{
        double r9 = simulateSeries7(winProbability(nl_ds_w_2, nl_ds_w_1),1.0 - winProbability(nl_ds_w_1, nl_ds_w_2));
        if (r9 > 0.5){
             nl_cs_w_1 = nl_ds_w_2;
        } else if (r9 < 0.5){
             nl_cs_w_1 = nl_ds_w_1;
        }else return NULL;
    }

    // WS
    if(nl_cs_w_1->wins > al_cs_w_1->wins){
        double r10 = simulateSeries7(winProbability(nl_cs_w_1, al_cs_w_1),1.0 - winProbability(al_cs_w_1, nl_cs_w_1));
        if (r10 > 0.5){
            ws_w = nl_cs_w_1;
        } else if (r10 < 0.5){
             ws_w = al_cs_w_1;
        }else return NULL;
    }else{
        double r10 = simulateSeries7(winProbability(al_cs_w_1, nl_cs_w_1),1.0 - winProbability(nl_cs_w_1, al_cs_w_1));
        if (r10 > 0.5){
            ws_w = al_cs_w_1;
        } else if (r10 < 0.5){
             ws_w = nl_cs_w_1;
        }else return NULL;
    }

    if (!ws_w) {
        printf("Simulation aborted due to tie.\n");
        return NULL;
    }
    
    // printf("\n--- 2025 Simulated Playoff Results ---\n");
    
    // printf("\nAL Wild Card Winners:\n");
    // printf("  WC1: %s\n", al_wc_w_1->name);
    // printf("  WC2: %s\n", al_wc_w_2->name);
    
    // printf("\nNL Wild Card Winners:\n");
    // printf("  WC1: %s\n", nl_wc_w_1->name);
    // printf("  WC2: %s\n", nl_wc_w_2->name);
    
    // printf("\nAL Division Series Winners:\n");
    // printf("  DS1: %s\n", al_ds_w_1->name);
    // printf("  DS2: %s\n", al_ds_w_2->name);
    
    // printf("\nNL Division Series Winners:\n");
    // printf("  DS1: %s\n", nl_ds_w_1->name);
    // printf("  DS2: %s\n", nl_ds_w_2->name);
    
    // printf("\nChampionship Series Winners:\n");
    // printf("  ALCS Winner: %s\n", al_cs_w_1->name);
    // printf("  NLCS Winner: %s\n", nl_cs_w_1->name);
    
    // printf("\n--- WORLD SERIES CHAMPION ---\n");
    // printf("The 2025 World Series Winner is: %s\n", ws_w->name);
    // printf("-----------------------------\n");

    return ws_w;
}

int monteCarloPlayoffs(int trials){
    getTeamById("TOR")->ws_wins = 0;
    getTeamById("SEA")->ws_wins = 0;
    getTeamById("CLE")->ws_wins = 0;
    getTeamById("NYA")->ws_wins = 0;
    getTeamById("BOS")->ws_wins = 0;
    getTeamById("DET")->ws_wins = 0;

    getTeamById("MIL")->ws_wins = 0;
    getTeamById("PHI")->ws_wins = 0;
    getTeamById("LAN")->ws_wins = 0;
    getTeamById("CHA")->ws_wins = 0;
    getTeamById("SDN")->ws_wins = 0;
    getTeamById("CIN")->ws_wins = 0;
    
    for(int i = 0; i < trials; i++){
        simulatePlayoffs()->ws_wins++;
    }

    qsort(team_list, team_count, sizeof(team *), compareWsWins);    
    printf("\n\n============== World Series Win Probability =============\n");
    for (int i = 0; i < team_count; i++) {
            if (team_list[i]->ws_wins > 0) {
                double probability = (double)team_list[i]->ws_wins / (double)trials * 100.0;
            
                printf("%s: %.2f%% (%d wins)\n", team_list[i]->name, probability, team_list[i]->ws_wins);
        } else {
            break; 
        }
    }
    printf("=========================================================\n");
    return 1;
}