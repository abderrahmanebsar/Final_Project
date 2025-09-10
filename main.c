#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>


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


struct Player p[200];

int playerCount = 0;
time_t now;  

//srand(time(NULL));

void DisplayPlayers(){
 if (playerCount == 0) {
        printf("\nNo players available!\n");
        return;
    }

    printf("\n--- All Players ---\n");

    for (int i = 0; i < playerCount; i++) {
        printf("\nPlayer %d:\n", i + 1);
        printf("ID              : %d\n", p[i].id);
        printf("Name            : %s\n", p[i].name);
        printf("Last Name       : %s\n", p[i].lastname);
        printf("Jersey Number   : %d\n", p[i].jerseyNumber);
        printf("Position        : %s\n", p[i].position);
        printf("Age             : %d\n", p[i].age);
        printf("Goals           : %d\n", p[i].goals);
        printf("Status          : %s\n", p[i].status);
        printf("Registration    : %s", ctime(&p[i].registrationDate)); 
    }
}

void AddPlayers(){

    int plyrs;

    printf("Enter how many player you want to enter : ");
    scanf("%d",&plyrs);
    getchar();

    if (plyrs == 0 )
    {
        printf("you need to entre at list one player !");
        return;
    }

    for (int i = 0; i < plyrs; i++)
    {

        printf("the player number #%d",i+1);

        //id
        p[playerCount].id = 10000000 + rand() % 90000000;
    
        //name
        getchar();
        printf("Enter the name : ");
        fgets(p[playerCount].name,30,stdin);
        p[playerCount].name[strcspn(p[playerCount].name, "\n")]= '\0';
    
        //last name
        printf("Enter the lastname : ");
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
    
    
        //registration date
         p[playerCount].registrationDate = time(NULL);
    
    
        playerCount++;
        
    }
}

//sort by the age
void SortPlayersByAge(){  
    int temp;
    for (int i = 0; i < playerCount - 1; i++)
    {
        for (int j = 0; j < playerCount - 1; j++)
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
            printf("Enter the new postion of the player :");
            fgets(p[i].position,30,stdin);
            p[i].position[strcspn(p[i].position, "\n")] = '\0';

            printf("Enter the new age of the player :");
            scanf("%d",&p[i].age);
            getchar();

            printf("Enter the new goals scored by the player :");
            scanf("%d",&p[i].goals);
            getchar();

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
            for (int i = 0; i < playerCount; i++)
            {
                for (int j = i; j < playerCount - 1; j++)
                {
                    p[j] = p[j + 1]; 
                }
                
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

//Recherche player
void SearchPlayer(){
   int choicesearching;

   printf("1.searching by Id \n");
   printf("2.searching by Name \n");

   printf("Enter : ");
   scanf("%d",&choicesearching);
   getchar();

   if (choicesearching == 1)
   {
   int SearchId;
   int found = 0;

    printf("enter the ID of the player you're searching for : ");
    scanf("%d",&SearchId);
    getchar();

    for (int i = 0; i < playerCount; i++)
    {
        if (p[i].id == SearchId)
        {
            printf("\nThe Player found\n");
            printf("ID              : %d\n", p[i].id);
            printf("Name            : %s\n", p[i].name);
            printf("Last Name       : %s\n", p[i].lastname);
            printf("Jersey Number   : %d\n", p[i].jerseyNumber);
            printf("Position        : %s\n", p[i].position);
            printf("Age             : %d\n", p[i].age);
            printf("Goals           : %d\n", p[i].goals);
            printf("Status          : %s\n", p[i].status);
            printf("Registration    : %s", ctime(&p[i].registrationDate));
            
            found = 1;
        }
        
    }
    if(!found){
        printf("the player not found!");
    }

   }else if(choicesearching == 2){

   char SearchName[30];
   int found = 0;

    printf("Enter the name of the player you're searching for : ");
    fgets(SearchName,30,stdin);
    SearchName[strcspn(SearchName,"\n")] = '\0';
    getchar();

    for (int i = 0; i < playerCount; i++)
    {
        if (strcmp(p[i].name, SearchName) == 0)
        {
            printf("\nThe Player found\n");
            printf("ID              : %d\n", p[i].id);
            printf("Name            : %s\n", p[i].name);
            printf("Last Name       : %s\n", p[i].lastname);
            printf("Jersey Number   : %d\n", p[i].jerseyNumber);
            printf("Position        : %s\n", p[i].position);
            printf("Age             : %d\n", p[i].age);
            printf("Goals           : %d\n", p[i].goals);
            printf("Status          : %s\n", p[i].status);
            printf("Registration    : %s", ctime(&p[i].registrationDate));
            
            found = 1;
        }
        
    }
    if(!found){
        printf("the player not found!\n");
    }
   }
   
}

int calculateAverage(){
    int sum = 0;
    int avg;

    for (int i = 0; i < playerCount; i++)
    {
        sum +=p[i].age;
    }

    avg = sum / playerCount;
    return avg;
}
void highScoring(){
    int numbergoal;
    int found = 0;

    printf("\n");
    printf("Enter the number of the goals : ");
    scanf("%d",&numbergoal);


    for (int i = 0; i < playerCount; i++)
    {
        if (p[i].goals > numbergoal)
        {
            printf("the player Score more then %d is %s\n",numbergoal, p[i].name );
            found = 1;
        }
        
    }

    if (!found)
    {
        printf("There No player Score More than %d goals\n",numbergoal);
    }

}
void highgoals(){
    int max;

    max = 0;
    for (int i = 1; i < playerCount; i++)
    {
        if (p[max].goals < p[i].goals)
        {
            max = i;
        }
    }

    printf("the player with the More goals is : %s\n",p[max].name);
    
}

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

    int average = calculateAverage();
    printf("\nStatistics\n");
    printf("total number of players in the team : %d\n",playerCount); 
    printf("the average age of players in the team : %d\n",average);
    highScoring();
    highgoals();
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
        printf("2. Create player\n");\
        printf("3. update player\n");
        printf("4. delete player\n");
        printf("5. search player\n");
        printf("6. Statistics\n");
        printf("7. Exit\n");

        printf("enter your choice : ");
        scanf("%d",&choice);


        switch (choice)
        {
        case 1:
            printf("1.Display on order age \n");
            printf("2.Display on order name \n");
            printf("3.Display on order postion \n");
            printf("enter your choice : ");
            scanf("%d", &choicesorting);
            getchar();

            if (choicesorting == 1) {
                SortPlayersByAge();
            } else if (choicesorting == 2) {
                SortPlayersByName();
            } else {
                SortPlayersByPosition();
            }

            DisplayPlayers(); 
            break;
        case 2:
            AddPlayers();
            break;
        case 3:
            updatePlayer();
            break;
        case 4:
            deletePlayer();
            break;
        case 5:
            SearchPlayer();
            break;
        case 6:
            Statistics();
            break;
        case 7:
            printf("Exiting program.\n");
            return 0;
        default:
            break;
        }


    }
    
}



//Note 

// strcmp returns:

// 0 if the strings are equal,

// < 0 if the first string is lexicographically less than the second,

// > 0 if the first string is lexicographically greater than the second.





