#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_PLAYERS 200
struct Player
{
    int id;
    char name[30];
    char lastname[30];
    int jerseyNumber;
    char position[30];
    int age;
    int goals;
    time_t registrationDate;   
    char status[30];
};


struct Player p[MAX_PLAYERS];
int playerCount = 0;
//time_t now;  


void toLowerCase(char str[]) {
    for (int i = 0; str[i]; i++) str[i] = tolower(str[i]);
}
int generateUniqueId(){
    static int lastId = 10000000;
    return lastId++;
}
//srand(time(NULL));
void AddPlayers(){

    if (playerCount >= MAX_PLAYERS)
    {
        printf("Player limit reached. Cannot add more players.\n");
        return;
    }
    
    int n;

    printf("Enter how many player you want to enter : ");
    scanf("%d",&n);
    getchar();

    if (n <= 0) {
        printf(" You must add at least one player!\n");
        return;
    }

    for (int i = 0; i < n; i++)
    {

         printf("\n--- Adding player #%d ---\n", i + 1);

        //id
        p[playerCount].id = generateUniqueId();
    
        //name
        printf("Enter the name : ");
        fgets(p[playerCount].name,30,stdin);
        p[playerCount].name[strcspn(p[playerCount].name, "\n")]= '\0';

    
        //last name
        printf("Enter the last name : ");
        fgets(p[playerCount].lastname,30,stdin);
        p[playerCount].lastname[strcspn(p[playerCount].lastname, "\n")]= '\0';

        //jersey number
        printf("Enter the jersey Number: ");
        scanf("%d",&p[playerCount].jerseyNumber);
        getchar();
    
    
        //postion
        printf("Enter the postion  (goalkeeper|defender|midfielder|strike) : ");
        fgets(p[playerCount].position,30,stdin);
        p[playerCount].position[strcspn(p[playerCount].position, "\n")]= '\0';
        toLowerCase(p[playerCount].position); 
    
    
        //age
        printf("Enter the Age: ");
        scanf("%d",&p[playerCount].age);
        getchar();
    
    
        //goals
        printf("Enter the goals: ");
        scanf("%d",&p[playerCount].goals);
        getchar();
    
        //status
        printf("Enter the Status  (starter|substitute) : ");
        fgets(p[playerCount].status,30,stdin);
        p[playerCount].status[strcspn(p[playerCount].status, "\n")]= '\0';
        toLowerCase(p[playerCount].status);


        //registration date
         p[playerCount].registrationDate = time(NULL);
    
    
        playerCount++;
        printf("Player added successfully!\n");
        
    }
}

void DisplayPlayers(){
 if (playerCount == 0) {
        printf("\n No players available!\n");
        return;
    }

    printf("\n--- All Players (%d total) ---\n", playerCount);

    for (int i = 0; i < playerCount; i++) {
        printf("\nPlayer #%d:\n", i + 1);
        printf("ID              : %d\n", p[i].id);
        printf("Name            : %s %s\n", p[i].name, p[i].lastname);
        printf("Jersey Number   : %d\n", p[i].jerseyNumber);
        printf("Position        : %s\n", p[i].position);
        printf("Age             : %d\n", p[i].age);
        printf("Goals           : %d\n", p[i].goals);
        printf("Status          : %s\n", p[i].status);
        printf("Registration    : %s", ctime(&p[i].registrationDate)); 
    }
}


//sort by the age
void SortPlayersByAge(){  
    for (int i = 0; i < playerCount - 1; i++)
    {
        for (int j = 0; j < playerCount - i - 1; j++)
        {
            if (p[j].age > p[j+1].age)
            {
                struct Player temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

//sort by the name
void SortPlayersByName(){
     for (int i = 0; i < playerCount - 1; i++) {
        for (int j = 0; j < playerCount - i - 1; j++) {
            if (strcmp(p[j].name, p[j + 1].name) > 0) {  
                struct Player temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

//sorting by postion 
int positionRank(char pos[30]) {
    if (strcmp(pos, "goalkeeper") == 0) return 1;
    if (strcmp(pos, "defender") == 0) return 2;
    if (strcmp(pos, "midfielder") == 0) return 3;
    if (strcmp(pos, "striker") == 0) return 4;
    return 5;
}


void SortPlayersByPosition(){
    if (playerCount == 0)
    {
        printf("\nNo players!\n");
        return;
    }
    for (int i = 0; i < playerCount - 1; i++)
    {
        for (int j = 0; j < playerCount - i - 1; j++)
        {
            if (positionRank(p[j].position) > positionRank(p[j + 1].position))
            {
                struct Player temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
            
        }
        
    }
    
}

//update the player
void updatePlayer(){
    int searchplayer;
    int found = 0;
    


    printf("enter the ID of the player you want to edit : ");
    scanf("%d",&searchplayer);
    getchar();

    for (int i = 0; i < playerCount; i++)
    {
        if (p[i].id == searchplayer)
        {
            int choice;
            printf("Do you want to update position?\n1. Yes\n2. No\nChoice: ");
            scanf("%d",&choice);
            getchar();
            if (choice == 1)
            {
                printf("Enter the new postion of the player :");
                fgets(p[i].position,30,stdin);
                p[i].position[strcspn(p[i].position, "\n")] = '\0'; 
                toLowerCase(p[i].position);
            }
            
            printf("Do you want to update age?\n1. Yes\n2. No\nChoice: ");
            scanf("%d",&choice);
            getchar();
            if (choice == 1)
            {
                printf("Enter the new age of the player :");
                scanf("%d",&p[i].age);
                getchar();
            }

            printf("Do you want to update goals?\n1. Yes\n2. No\nChoice: ");
            scanf("%d",&choice);
            getchar();
            if (choice == 1)
            {
                printf("Enter the new numbers of goals scored by the player :");
                scanf("%d",&p[i].goals);
                getchar();

            }

            printf("Player with ID %d updated successfully.\n", searchplayer);
            found = 1;
            break;
        }
        
    }
    
    if (!found)
    {
        printf("Player not found!");
    }
}

//delete the player
void deletePlayer(){
   int searchplayer;
   int found = 0;

    printf("enter the ID of the player you want to delete : ");
    scanf("%d",&searchplayer);
    getchar();

    for (int i = 0; i < playerCount; i++)
    {
        if (p[i].id == searchplayer)
        {
            for (int j = i; j < playerCount - 1; j++)
            {
                p[j] = p[j + 1]; 
            }

            playerCount--;
            found = 1;
            printf("Player with ID %d deleted successfully. \n",searchplayer);
            break;
        }
        
    }
    
    if (!found)
    {
        printf("Player not found!");
    } 
}


void PrintPlayer(struct Player p) {
    printf("\n--- Player Found ---\n");
    printf("ID              : %d\n", p.id);
    printf("Name            : %s\n", p.name);
    printf("Last Name       : %s\n", p.lastname);
    printf("Jersey Number   : %d\n", p.jerseyNumber);
    printf("Position        : %s\n", p.position);
    printf("Age             : %d\n", p.age);
    printf("Goals           : %d\n", p.goals);
    printf("Status          : %s\n", p.status);
    printf("Registration    : %s", ctime(&p.registrationDate));
}

//Recherche player
void SearchPlayer(){
   int choice;

    printf("1. Search by ID\n");
    printf("2. Search by Name\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    getchar();
    int found = 0;

   if (choice == 1)
   {
       int id;
       printf("Enter the ID of the player you're searching for: ");
       scanf("%d", &id);
       getchar();

    for (int i = 0; i < playerCount; i++)
    {
        if (p[i].id == id)
        {
            PrintPlayer(p[i]);
            found = 1;
            break;
        }
        
    }

   }else if(choice == 2){

    char name[30];
    printf("Enter the name of the player you're searching for : ");
    fgets(name,30,stdin);
    name[strcspn(name,"\n")] = '\0';
    toLowerCase(name);

    for (int i = 0; i < playerCount; i++)
    {
        char tempName[30];
        strcpy(tempName, p[i].name);
        toLowerCase(tempName);
        if (strcmp(tempName, name) == 0)
        {
            PrintPlayer(p[i]);
            found = 1;
        }
        
    }
}
if(!found){
    printf("the player not found!\n");
}
   
}

//average age of players
double  calculateAverage(){
    if (playerCount == 0) {
        return 0.0; 
    }
    int sum = 0;
    for (int i = 0; i < playerCount; i++)
    {
        sum +=p[i].age;
    }

    return (double)sum / playerCount;
}


//players who scored more than a certain number of goals
void HighScoringPlayers(int threshold){
    int found = 0;

    printf("\nPlayers who scored more than %d goals:\n", threshold);

    for (int i = 0; i < playerCount; i++)
    {
        if (p[i].goals > threshold)
        {
            printf(" - %s %s (%d goals)\n", p[i].name, p[i].lastname, p[i].goals);
            found = 1;
        }
        
    }

    if (!found)
    {
        printf("No player scored more than %d goals.\n", threshold);
    }

}

//the player with the most goals
void TopScorer(){
    if (playerCount == 0) {
        printf("No players available.\n");
        return;
    }
    int maxIndex = 0;
    for (int i = 1; i < playerCount; i++)
    {
        if (p[i].goals > p[maxIndex].goals)
        {
            maxIndex = i;
        }
    }

    printf("Top scorer: %s %s with %d goals.\n", p[maxIndex].name, p[maxIndex].lastname, p[maxIndex].goals);
    
}
// the younger and oldre player
void MinMaxAge(){
    int min = 0, max = 0;
    for (int i = 1; i < playerCount; i++)
    {
        if(p[i].age > p[max].age){
            max = i;
        }

        if (p[i].age < p[min].age)
        {
            min = i;
        }
    }

    printf("the younger player on the team : %s\n",p[min].name);
    printf("the older player on the team : %s\n",p[max].name);
}


void Statistics(){
    if (playerCount == 0) {
        printf("No players available.\n");
        return;
    }

    double average = calculateAverage();
    printf("\n--- Team Statistics ---\n");
    printf("Total players       : %d\n", playerCount);
    printf("Average age         : %.2f\n", average);

    int goalThreshold = 5;

    HighScoringPlayers(goalThreshold);
    TopScorer();
    MinMaxAge();
}


int main() {
    int choice;
    int choicesorting;


    while (1)
    {
        printf("\n Menu \n");
        printf("----------------\n");
        printf("1. Display players\n");
        printf("2. Create player\n");
        printf("3. Update player\n");
        printf("4. Delete player\n");
        printf("5. Search player\n");
        printf("6. Statistics\n");
        printf("7. Exit\n");

        printf("Enter your choice : ");
        if (scanf("%d",&choice)  != 1)
        {
            printf("Invalid input! Please enter a numbr.\n");
            while (getchar() != '\n');
            continue;
        }
        

        switch (choice)
        {
        case 1:
            printf("1.Display by age \n2. Display by name\n3. Display by postion\n");
            printf("enter your choice : ");
            if (scanf("%d",&choicesorting) != 1)
            {
                printf("Invalide input!\n");
                while (getchar() != '\n');
                continue;
            }
            getchar(); // consume newline
            

            switch (choicesorting)
            {
                case 1: SortPlayersByAge(); break;
                case 2: SortPlayersByName(); break;
                case 3: SortPlayersByPosition(); break;
                default: printf("Invalid sorting choice!\n"); break;

            }
            DisplayPlayers();
            break;

        case 2: AddPlayers(); break;
        case 3: updatePlayer(); break;
        case 4: deletePlayer(); break;
        case 5: SearchPlayer(); break;
        case 6: Statistics(); break;
        case 7:
            printf("Exiting program.\n");
            return 0;
        default:
            printf("Invalid choice!Please try again.\n");
            break;
        }


    }
    
}



//Note 

// strcmp returns:

// 0 if the strings are equal,

// < 0 if the first string is lexicographically less than the second,

// > 0 if the first string is lexicographically greater than the second.




// scanf("%d", &choice) → fails, returns 0

// while(getchar() != '\n'); → removes a, b, c, and \n from buffer

// Next scanf will now wait for fresh input from the user




