# include <stdio.h> 
# include <time.h> 

int main ()
{
    time_t now = time(NULL); 
    struct tm *current_time = localtime(&now);

    printf("Date : %d/%d/%d\n", current_time -> tm_mday, current_time -> tm_mon, current_time -> tm_year + 1900);
    printf("Time : %d:%d", current_time -> tm_hour, current_time -> tm_min); 

    return 0; 
}