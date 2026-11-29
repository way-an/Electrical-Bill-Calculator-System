# include <stdio.h>
# include <time.h> 

int printing_receipt (char name[], char user[]); 
void get_time (FILE *target); 


int main ()
{
    char name[] = "Way";
    char user[] = "2512021922"; 

    printing_receipt (name, user); 
    get_time(stdout);

    return 0; 
}

int printing_receipt (char name[], char user[])
{
    int margin = 21; 
    int margin1 = 11; 

    FILE *pFile = fopen("Bill Receipt.txt", "w");

    if (pFile == NULL){
        printf("File cannot be open.");
        return 1; 
    }

    fprintf(pFile, "\n\n");
    fprintf(pFile, "%*s%s\n", margin, " ", "-------------------------------------");
    fprintf(pFile, "%*s%s\n", margin, " ", "| UniMap's Electric Bill Calculator |");
    fprintf(pFile, "%*s%s\n", margin, " ", "|        BUMITA B-L4-1 Fridge       |");
    fprintf(pFile, "%*s%s\n", margin, " ", "-------------------------------------");
    fprintf(pFile, "\n");

    fprintf(pFile, "%*s%s\n\n", margin1, " ", "=========================================================");

    fprintf(pFile, "%*s%s%s\n", margin1, " ", "Name \t:  ", name); // RMB to change the array 
    fprintf(pFile, "%*s%s%s\n", margin1," ", "Username \t:  ", user);

    get_time (pFile);




    return 2;
}
    
void get_time (FILE *target)
{
    
    time_t now = time(NULL); 
    struct tm *current_time = localtime(&now);

    fprintf(target,"%11sDate \t:  %d/%d/%d\n"," ", current_time -> tm_mday, current_time -> tm_mon + 1, current_time -> tm_year + 1900);
   
}

