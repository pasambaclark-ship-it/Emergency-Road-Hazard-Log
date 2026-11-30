#include <stdio.h>
#include <string.h>
#include<windows.h>

/*Welcome to our "Community Road Hazard Reporting and Tracking System". 
We developed this project during the ASEAN Summit after brainstorming ideas for a text file-based project 
that would be innovative yet practical and useful not only for us students but also for the community. 
Since there have been numerous unreported road blockages due to the Summit, we decided to base our project on this issue. 
However, our system covers not only blocked roads but also other possible road hazards that may hinder travel, 
helping commuters, drivers, and everyday Filipinos become more aware of road conditions and potential travel obstacles.*/

/*
Although this project does not provide real-time updates, and its reports may require verification, 
it can still help users record and share road hazards through a simple text file. 
Users can independently use the system to document hazards and share their saved reports with 
local responders and community members to help them stay informed about possible road conditions and travel obstacles.
*/

/*This project contains the following features:
1. Adding Road-Hazards -  Records the location, hazard type, description, reporter, date reported,
   and current status in hazards.txt.
2. Viewing Hazards -  Displays all reports saved in hazards.txt.
3. Searching Hazards - Finds and displays reports containing a location or hazard keyword.
4. Updating Hazards - Finds a report by location, marks it as cleared, and records the date cleared.
*/

/*The respective assigned parts:
1. Adding Road-hazards - Maigue, Riyanna Margo
2. Viewing hazards - Pasamba, Clark
3. Searching hazards - Pasamba, Clark
4. Updating hazards - Urdelas, Braxten
*/

/*Lastly, a few comments are included throughout the major sections of our code to briefly explain the purpose of each section.*/

#define HAZARD_FILE "hazards.txt"
#define LOCATION_SIZE 100
#define TYPE_SIZE 50            /* File name and maximum input sizes used throughout the program. */
#define DESCRIPTION_SIZE 200
#define NAME_SIZE 50
#define DATE_SIZE 20
#define STATUS_SIZE 20
#define LINE_SIZE 512

    // Assigned to Maigue, Riyanna Margo
// Adds a new hazard report to the text file.
void addHazard(void)
{
    char location[LOCATION_SIZE];
    char hazardType[TYPE_SIZE];
    char description[DESCRIPTION_SIZE];
    char reportedBy[NAME_SIZE];
    char dateReported[DATE_SIZE];
    char status[STATUS_SIZE];
    char dateCleared[DATE_SIZE];
    char choiceText[10];
    int choice;
    char again[10];
    FILE *fp;

    do
    {
        // This collects the location and details for this report.
        Sleep(400);
        printf("\n===== REPORT ROAD HAZARD =====\n");
    
    printf("Enter location: ");
    fgets(location, sizeof(location), stdin);
    location[strcspn(location, "\n")] = '\0';

    printf("Enter hazard type: ");
    fgets(hazardType, sizeof(hazardType), stdin);
    hazardType[strcspn(hazardType, "\n")] = '\0';

    printf("Enter description: ");
    fgets(description, sizeof(description), stdin);
    description[strcspn(description, "\n")] = '\0';

    printf("Enter reporter name: ");
    fgets(reportedBy, sizeof(reportedBy), stdin);
    reportedBy[strcspn(reportedBy, "\n")] = '\0';

    printf("Enter date reported (YYYY-MM-DD): ");
    fgets(dateReported, sizeof(dateReported), stdin);
    dateReported[strcspn(dateReported, "\n")] = '\0';

    do{
    printf("1. Blocked (active hazard or closure)\n");
    printf("2. Cleared (already reopened)\n");
    printf("Enter 1 or 2: ");

    fgets(choiceText, sizeof(choiceText), stdin);
    choiceText[strcspn(choiceText, "\n")] = '\0';

    if (strcmp(choiceText, "1") == 0)
        choice = 1;
    else if (strcmp(choiceText, "2") == 0)
        choice = 2;
    else
    {
        choice = 0;
        printf("Invalid choice. Please enter 1 or 2.\n");
    }
    } while (choice != 1 && choice != 2);

    // Set the status and cleared date based on the user's choice.
    if (choice == 1)
    {
        strcpy(status, "Blocked");
        strcpy(dateCleared, "N/A");
    }
    else
    {
        strcpy(status, "Cleared");
        printf("Enter date cleared (YYYY-MM-DD): ");
        fgets(dateCleared, sizeof(dateCleared), stdin);
        dateCleared[strcspn(dateCleared, "\n")] = '\0';
    }
    // This rejects the separator character so the saved fields stay readable.
    if (strchr(location, '|') != NULL || strchr(hazardType, '|') != NULL ||
        strchr(description, '|') != NULL || strchr(reportedBy, '|') != NULL ||
        strchr(dateReported, '|') != NULL || strchr(dateCleared, '|') != NULL)
    {
        printf("Do not use the | character in any answer. Report not saved.\n");
        return;
    }
    // This opens the file in append mode so older reports are kept.
    fp = fopen(HAZARD_FILE, "a");
    if (fp == NULL)
    {
        printf("Could not open hazards.txt. The report was not saved.\n");
        return;
    }
    // This saves all report fields on one pipe-separated line for easy viewing.
    fprintf(fp, "%s|%s|%s|%s|%s|%s|%s\n",
            location, hazardType, description, reportedBy,
            dateReported, status, dateCleared);

    fclose(fp);
    Sleep(400);
    printf("Hazard report saved.\n");
    printf("\nWould you like to add another report? (Y/N): ");
    fgets(again, sizeof(again), stdin);

    } while (again[0] == 'y' || again[0] == 'Y');
}

        // Assigned to Pasamba, Clark
// Displays every saved report by reading the file one line at a time.
void viewHazards(void)
{
    char location[LOCATION_SIZE];
    char line[LINE_SIZE];
    char hazardType[TYPE_SIZE];
    char description[DESCRIPTION_SIZE];
    char reportedBy[NAME_SIZE];
    char dateReported[DATE_SIZE];
    char status[STATUS_SIZE];
    char dateCleared[DATE_SIZE];
    FILE *fp;

    fp = fopen(HAZARD_FILE, "r");

    if (fp == NULL)
    {
        printf("No hazard reports found.\n");
        return;
    }

    Sleep(300);
    printf("\n===== ALL HAZARD REPORTS =====\n");

    while (fgets(line, sizeof(line), fp) != NULL)
{
    if (sscanf(line,
        "%99[^|]|%49[^|]|%199[^|]|%49[^|]|%19[^|]|%19[^|]|%19[^\n]",
        location, hazardType, description, reportedBy,
        dateReported, status, dateCleared) == 7)
    {
        printf("\nLocation: %s\n", location);
        printf("Hazard type: %s\n", hazardType);
        printf("Description: %s\n", description);
        printf("Reported by: %s\n", reportedBy);
        printf("Date reported: %s\n", dateReported);
        printf("Status: %s\n", status);
        printf("Date cleared: %s\n", dateCleared);
        printf("------------------------------\n");
    }
    else
    {
        printf("Could not read this report: %s", line);
    }
}
    fclose(fp);
}

        // Assigned to Pasamba, Clark
// Searches the saved report lines for a user-entered word or phrase.
void searchHazards()
{
    char searchText[LOCATION_SIZE];
    char line[LINE_SIZE];
    FILE *fp;
    int found = 0;

    printf("Enter a location or hazard to search (case-sensitive): ");
    fgets(searchText, sizeof(searchText), stdin);
    searchText[strcspn(searchText, "\n")] = '\0';

    // Do not search when the user entered an empty query.
    if (searchText[0] == '\0')
    {
        printf("Please enter something to search for.\n");
        return;
    }

    fp = fopen(HAZARD_FILE, "r");
    if (fp == NULL)
    {
        printf("No hazard reports found.\n");
        return;
    }
    Sleep(300);
    printf("\n===== SEARCH RESULTS =====\n");

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (strstr(line, searchText) != NULL)
        {
            printf("%s", line);
            found = 1;
        }
    }

    if (found == 0)
    {
        printf("No matching hazard report found.\n");
    }

    fclose(fp);
}

        // Assigned to Urdelas, Braxten
// Finds a report by location and changes its status to Cleared.
void updateHazardStatus()
{
    char searchLocation[LOCATION_SIZE];
    char dateCleared[DATE_SIZE];
    char line[LINE_SIZE];

    char location[LOCATION_SIZE];
    char hazardType[TYPE_SIZE];
    char description[DESCRIPTION_SIZE];
    char reportedBy[NAME_SIZE];
    char dateReported[DATE_SIZE];
    char status[STATUS_SIZE];
    char oldDateCleared[DATE_SIZE];

    FILE *fp;
    FILE *temp;
    FILE *check;

    int found = 0;
    int validDate;
    int i;

    Sleep(300);
    printf("\n===== UPDATE HAZARD STATUS =====\n");

    printf("Enter location of the hazard to update: ");
    fgets(searchLocation, sizeof(searchLocation), stdin);
    searchLocation[strcspn(searchLocation, "\n")] = '\0';

    if (strchr(searchLocation, '|') != NULL)
    {
        printf("Location cannot contain the | character.\n");
        return;
    }

    fp = fopen(HAZARD_FILE, "r");

    if (fp == NULL)
    {
        printf("No hazard reports found.\n");
        return;
    }
    // This avoids overwriting a temporary file that may already exist.
    check = fopen("hazards_update_temp.tmp", "r");
    if (check != NULL)
    {
        fclose(check);
        fclose(fp);
        printf("Temporary file already exists. No files were changed.\n");
        return;
    }

    temp = fopen("hazards_update_temp.tmp", "w");

    if (temp == NULL)
    {
        printf("Could not create temporary file.\n");
        fclose(fp);
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        // This splits the saved line back into its report fields.
        if (sscanf(line,
            "%99[^|]|%49[^|]|%199[^|]|%49[^|]|%19[^|]|%19[^|]|%19[^\n]",
            location, hazardType, description, reportedBy,
            dateReported, status, oldDateCleared) != 7)
        {
            fprintf(temp, "%s", line);
            continue;
        }
        // This updates only the record whose location matches the user input.
        if (strcmp(location, searchLocation) == 0)
        {
            found = 1;
            printf("\n===== HAZARD REPORT FOUND =====\n");
            printf("Location: %s\n", location);
            printf("Hazard Type: %s\n", hazardType);
            printf("Description: %s\n", description);
            printf("Reported By: %s\n", reportedBy);
            printf("Date Reported: %s\n", dateReported);
            printf("Current Status: %s\n", status);

            if (strcmp(status, "Cleared") == 0)
            {
                printf("\nThis hazard is already Cleared.\n");
                fprintf(temp, "%s", line);
            }
            else
            {
                do
                {
                    validDate = 1;
                    printf("\nEnter date cleared (YYYY-MM-DD): ");

                    if (fgets(dateCleared, sizeof(dateCleared), stdin) == NULL)
                    {
                        fclose(fp);
                        fclose(temp);
                        remove("hazards_update_temp.tmp");
                        return;
                    }

                    dateCleared[strcspn(dateCleared, "\n")] = '\0';

                    if (strlen(dateCleared) != 10)
                    {
                        validDate = 0;
                    }
                    else
                    {
                        for (i = 0; i < 10; i++)
                        {
                            if (i == 4 || i == 7)
                            {
                                if (dateCleared[i] != '-')
                                {
                                    validDate = 0;
                                }
                            }
                            else if (dateCleared[i] < '0' || dateCleared[i] > '9')
                            {
                                validDate = 0;
                            }
                        }
                    }

                    if (validDate == 0)
                    {
                        printf("Invalid date format. Use YYYY-MM-DD.\n");
                    }
                } while (validDate == 0);

                strcpy(status, "Cleared");

                fprintf(temp, "%s|%s|%s|%s|%s|%s|%s\n",
                        location, hazardType, description,
                        reportedBy, dateReported, status, dateCleared);
            }
        }
        else
        {
            fprintf(temp, "%s", line);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found == 0)
    {
        printf("\nNo matching hazard report found.\n");
        remove("hazards_update_temp.tmp");
        return;
    }
    // This keeps the original file safe while replacing it with the updated copy.
    check = fopen("hazards_update_backup.bak", "r");
    if (check != NULL)
    {
        fclose(check);
        remove("hazards_update_temp.tmp");
        printf("Backup file already exists. No files were changed.\n");
        return;
    }

    if (rename(HAZARD_FILE, "hazards_update_backup.bak") != 0)
    {
        printf("Could not protect the original file.\n");
        remove("hazards_update_temp.tmp");
        return;
    }

    if (rename("hazards_update_temp.tmp", HAZARD_FILE) != 0)
    {
        printf("Could not replace the original file. Restoring backup.\n");
        rename("hazards_update_backup.bak", HAZARD_FILE);
        remove("hazards_update_temp.tmp");
        return;
    }

    remove("hazards_update_backup.bak");
    Sleep(400);
    printf("\nHazard records updated successfully!\n");
}

// The codes main function.
int main()
{
    int choice;
    char choiceText[10];

    do
    {
        Sleep(300);
        printf("\n====================================\n");
        printf("           ROAD HAZARD LOG\n");
        printf("====================================\n");

        printf("[1] Add Hazard Report\n");
        printf("[2] View All Hazard Reports\n");
        printf("[3] Search Hazard Report\n");
        printf("[4] Update Hazard Status\n");
        printf("[5] Exit\n");

        printf("------------------------------------\n");
        printf("Enter your choice: ");

        fgets(choiceText, sizeof(choiceText), stdin);
        choiceText[strcspn(choiceText, "\n")] = '\0';

        if (strcmp(choiceText, "1") == 0){
            choice = 1;
        }
        else if (strcmp(choiceText, "2") == 0){
             choice = 2;
        }     
        else if (strcmp(choiceText, "3") == 0){
            choice = 3;
        }     
        else if (strcmp(choiceText, "4") == 0){
            choice = 4;
        }     
        else if (strcmp(choiceText, "5") == 0){
            choice = 5;
        }     
        else{
            choice = 0;
        } 

        switch (choice)
        {
            case 1:
                addHazard();
                break;

            case 2:
                viewHazards();
                break;

            case 3:
                searchHazards();
                break;

            case 4:
                updateHazardStatus();
                break;

            case 5:
                printf("\nThank you for using Road Hazard Log!\n");
                break;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }

    } while (choice != 5);

    return 0;
}