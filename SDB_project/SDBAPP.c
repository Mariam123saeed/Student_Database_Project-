/***********************************************************************************************************************
 * ******************************************* Auther: Mariam Saeed  ***************************************************
 * ******************************************* Date  : 7/8/2024      ***************************************************
************************************************************************************************************************/


#include "SDB.h"
#include <stdio.h>
 
/********************************************************************************************************************** */
/*This function is implemented this way to : provide a user-friendly interface for performing various actions
on the student database.
It uses a switch statement to handle different choices, making the code more organized and easier to manage.*/

void SDB_action (uint8 choice)
{
    // Declare variables to hold student ID, count of students, and list of student IDs
     uint32 ID;
     uint8 count;
     uint32 list[MAX_STUDENTS];
        // Use a switch statement to handle different choices
        switch (choice)
        {
        case 1:
            SDB_AddEntry();  // Add a new student entry
            break;
        case 2:
            //Get and print the total number of students in the database
            printf("Total students in database : %d\n",SDB_GetUsedSize());
            break;
        case 3:
            // Prompt the user to enter the student ID to retrieve data
            printf("Enter the ID of student you want to get his data\n");
            scanf("%lu",&ID);
            SDB_ReadEntry(ID);  // Read and print the student's data
            break;
        case 4:
            // Get the list of student IDs and print them
            SDB_GetList( & count, list);
            printf("List of student IDs:\n");
            for (int32 i = 0; i < count; i++) 
            {
                printf("%ld ", list[i]);
            }
            printf("\n");
            break;
         case 5:
            // Prompt the user to enter the student ID to check existence
            printf("Enter the ID of student\n");
            scanf("%lu",&ID);
            // Check if the student ID exists and print the result
            if (SDB_IsIdExist(ID)) 
            {
                printf("Student with ID %lu exists.\n", ID);
            } 
            else 
            {
                printf("Student with ID %lu does not exist.\n", ID);
            } 
            break;
        case 6:
             // Prompt the user to enter the student ID to delete
            printf("Enter the ID of student you want to delete his data\n");
            scanf("%lu",&ID);
            SDB_DeletEntry(ID);
            break;
        case 7:
            // Check if the database is full and print the result
            if (SDB_IsFull()) 
            {
                printf("The database is full.\n");
            } 
            else 
            {
                printf("The database is not full.\n");
            }
            break;
        case 0:
            // Exit the program
             printf ("EXIT...\n");
            break;
        default :
             // Handle invalid choices
             printf("Invalid choice ...\n ");
             break;
         
        }
}
/********************************************************************************************************************** */
/*This function is implemented this way to : provide a user-friendly interface for interacting with the student database.
It continuously displays the menu options, reads the user’s choice,
and performs the corresponding action until the user chooses to exit.*/
void SDB_APP ()
{
    // Infinite a super loop to keep the application running
    while(1)
    {
        // Declare a variable to store the user's choice
        uint8 choose;
        // Display the menu options to the user
        printf("WELCOME :)\n");
        printf("1. To add entry, Enter 1\n");
        printf("2. To get used size in database, Enter 2\n");
        printf("3. To read student data, Enter 3 \n");
        printf("4. To get the list of all student IDs, Enter 4\n");
        printf("5. To check is ID is existed, Enter 5 \n");
        printf("6. To delete student data, Enter 6\n");
        printf("7. To check is database is full, Enter 7\n");
        printf("8. To exit enter 0\n");
        printf("Enter your choice: ");
        // Read the user's choice
        scanf("%hhu",&choose);
        // Call the function to perform the action based on the user's choice
        SDB_action(choose);
        // If the user chooses to exit, break the loop
        if(choose==0)
        {
            break;
        }
    }
}