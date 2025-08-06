/***********************************************************************************************************************
 * ******************************************* Auther: Mariam Saeed  ***************************************************
 * ******************************************* Date  : 7/8/2024      ***************************************************
************************************************************************************************************************/


#include "SDB.h"
#include <stdio.h>
#include <stdlib.h>
 
 
Node * start=NULL;  //pointer to  start (head)Node 
/********************************************************************************************************************* */
/* 1- Function to check if the database is full

  This function is implemented this way to check if the system can allocate memory for a new node,
 which indirectly indicates whether the system’s memory is full or not. Here’s a breakdown of why this approach is used:
1-Memory Allocation Check: The function attempts to allocate memory for a new node using malloc(). If malloc() returns NULL,
 it means that the system is out of memory, and thus, the list is considered "full".
2-This is a quick and effective way to check memory availability2.
3- If the memory allocation is successful, the function immediately frees the allocated memory using
 free(). This ensures that no memory is wasted and the system’s memory state remains unchanged1.
4-Simplicity: This method is straightforward and easy to implement. I  */
bool SDB_IsFull ()
{
    Node *ptr =(Node*)malloc(sizeof(Node)); // create a Node 
    if(ptr==NULL)     // check The Node is full ?
    {
        return TRUE;     // Memory allocation failed,list is full
    } 
     
    free(ptr);           // Free the allocated memory
    return FALSE;        // Memory allocation succeeded, list is not full
   
}
/********************************************************************************************************************* */
/* 2-Create list 

This function is implemented this way: to ensure that a new node is created only if there is enough memory
available.It also initializes the node with the provided data and sets the next pointer to NULL, 
preparing it to be added to a linked list.*/ 
Node* SDB_createNode(student data)
{
    Node* newNode = (Node*)malloc(sizeof(Node)); //// Allocate memory for a new node
    // Check if memory allocation failed
    if (newNode == NULL) 
    {
        // Print an error message if memory allocation failed
        printf("Memory allocation failed. The list is full.\n");
        return NULL;   // Return NULL to indicate failure it means there is no available memory
    }
    newNode->data = data;   // Assign the provided data to the new node
    newNode->next = NULL;   // Initialize the next pointer of the new node to NULL
    return newNode;         // Return the pointer to the newly created node
}
/********************************************************************************************************************* */
/* 3- Function to add a student entry to the linked list

This function is implemented this way : to ensure that a new student entry is added only if there is 
enough memory available and the input data is valid.
It also links the new node to the existing list, maintaining the list structure*/
bool SDB_AddEntry()
{
    // Check if the database is full
    if (SDB_IsFull()) 
    {
        // Print an error message if the database is full
        printf("Database is full. Cannot add more students.\n");
        return FALSE;  // Return FALSE to indicate failure
    }
     
    student new_student;  // Declare a variable to hold the new student's data
    printf("Please Enter student information :\n");
    // Prompt the user for the required data
    printf("Enter student ID: ");
    //Reads the student ID from the user input and checks if the input is valid.
    if ((scanf("%lu", &new_student.Student_ID) != 1) && (SDB_IsIdExist (new_student.Student_ID))) 
         { printf("The Data is not correct Or this ID is already exist\n");return FALSE;}

    printf("Enter student year: ");
    //Reads the student Year from the user input and checks if the input is valid.
    if (scanf("%lu", &new_student.Student_year) != 1) {printf("The Data is not correct\n");return FALSE;}

    printf("Enter Course 1 ID: ");
    //Reads the course1 ID from the user input and checks if the input is valid.
    if (scanf("%lu", &new_student.Course1_ID) != 1) {printf("The Data is not correct\n");return FALSE;}

    printf("Enter Course 1 grade: ");
    //Reads the course1 grade from the user input and checks if the input is valid.
    if (scanf("%lu", &new_student.Course1_grade) != 1) {printf("The Data is not correct\n");return FALSE;}

    printf("Enter Course 2 ID: ");
    //Reads the course2 ID from the user input and checks if the input is valid.
    if (scanf("%lu", &new_student.Course2_ID) != 1) {printf("The Data is not correct\n");return FALSE;}

    printf("Enter Course 2 grade: ");
    //Reads the course2 grade from the user input and checks if the input is valid.
    if (scanf("%lu", &new_student.Course2_grade) != 1) {printf("The Data is not correct\n");return FALSE;}

    printf("Enter Course 3 ID: ");
    //Reads the course3 ID from the user input and checks if the input is valid.
    if (scanf("%lu", &new_student.Course3_ID) != 1) {printf("The Data is not correct\n");return FALSE;}

    printf("Enter Course 3 grade: ");
    //Reads the course3 grade from the user input and checks if the input is valid.
    if (scanf("%lu", &new_student.Course3_grade) != 1) {printf("The Data is not correct\n");return FALSE;}
    // Create a new node with the student data
    Node* newNode = SDB_createNode(new_student);
    if(newNode==NULL)   // Check if the node creation failed
    {
        //Print failure message
        printf("Unfortunately, you could not add a new student\n ");
         return FALSE;
    }
        //Link New Node With List 
		newNode->next = start;
		start =newNode;
        // Print a success message
        printf("Student added successfully.\n");
        return TRUE;  // Return TRUE to indicate success

    
}
/********************************************************************************************************************* */
/* 4-delete the student data with the given id.
This function is implemented this way : to ensure that the node with the given ID is deleted correctly,
whether it is the first node or any other node in the list.
It also handles memory management and provides feedback to the user.*/
void SDB_DeletEntry (uint32 id)
{
    Node *temp = NULL;   //Declares a temporary pointer to hold the node to be deleted
    // Check if the first student in the list has the given ID
    if((start!=NULL) && (start->data.Student_ID == id))
    {
        temp = start;   // If so, set temp to point to the first node
        start = start->next;  // Move the start pointer to the next node
        free(temp);     // Free the memory of the deleted node
        temp =NULL;     // Set temp to NULL for safety
        printf("Student with ID %lu deleted successfully.\n", id);  // Print a success message
    }
    // If the student to be deleted is not the first node
    else
    {
        //Declares a pointer to traverse the list.
        Node *ptr = start;
        // Traverse the list to find the node with the given ID
        while(ptr->next!=NULL)
        {
            if(ptr->next->data.Student_ID == id) //Checks if the next node has the given ID.
            {
                // Set temp to point to the node to be deleted
                temp = ptr->next;
                break;   //Exits the loop once the node is found.
            }
            // Move to the next node
            ptr = ptr->next;

        }
        // If the node with the given ID was not found
        if(ptr->next ==NULL)
        {
            // Print an error message
            printf("Student with ID %lu is not in the List\n",id);
        }
        // If the node with the given ID was found
        else
        {
            ptr->next = temp->next;  // Link the previous node to the next node
            free(temp);  // Free the memory of the deleted node
            temp = NULL; // Set temp to NULL for safety
            // Print a success message
            printf("Student with ID %lu deleted successfully.\n", id);
        }

    }
    return;  // Return for more safety
}
/********************************************************************************************************************** */
/* 5-print the data of student by using student_ID

This function is implemented this way to ensure that it efficiently searches through the linked list,
prints the student’s information if found,
and handles the case where the student is not found by providing appropriate feedback.*/
bool SDB_ReadEntry(uint32 id) 
{
    // Initialize a pointer to traverse the list starting from the head node
    Node *temp = start;

    // Traverse the list to find the node with the given ID
    while (temp != NULL) 
    {
        // Check if the current node's student ID matches the given ID
        if (temp->data.Student_ID == id) {
            // Print the student's information
            printf("Student_ID : %lu\n", temp->data.Student_ID);
            printf("Year : %lu\n", temp->data.Student_year);
            printf("Course1_ID : %lu\n", temp->data.Course1_ID);
            printf("Course1_Grade : %lu\n", temp->data.Course1_grade);
            printf("Course2_ID : %lu\n", temp->data.Course2_ID);
            printf("Course2_Grade : %lu\n", temp->data.Course2_grade);
            printf("Course3_ID : %lu\n", temp->data.Course3_ID);
            printf("Course3_Grade : %lu\n", temp->data.Course3_grade);
            return TRUE; // Return TRUE if the student is found
        }
        temp = temp->next; // Move to the next node
    }

    // Print a message if the student is not found
    printf("Student with ID %lu not found.\n", id);
    return FALSE; // Return FALSE if the student is not found
}

/********************************************************************************************************************* */
/*6-get the list of IDS 

This function is implemented this way : to efficiently traverse the linked list, collect all student IDs,
and count the number of students. 
It ensures that the count and list are updated correctly and provides a simple way to retrieve the list of student IDs.*/
void SDB_GetList (uint8 * count, uint32 * list)
{
    // Initialize a pointer to traverse the list starting from the head node
    Node *temp = start;
    *count = 0; // Initialize the count to 0
    //Traverse the linked list and collect IDs
    while(temp!=NULL)
    {
        // Store the current node's student ID in the list array
        list[*count] = temp->data.Student_ID;
        (*count)++;  // Increment the count
        temp=temp->next;  // Move to the next node
    }
    return; //For more safety

}
/********************************************************************************************************************* */
/* 7-get the number of students of the list

This function is implemented this way to efficiently traverse the linked list and count the number of nodes (students). 
It ensures that the count variable is updated correctly and provides a simple way
to retrieve the total number of students in the list.*/
uint8 SDB_GetUsedSize()
{
    uint8 count=0;  // Initialize the count to 0
    // Initialize a pointer to traverse the list starting from the head node
    Node * temp = start;
    //Traverse the linked list and count the nodes(students)
    while(temp!=NULL)
    {
         count ++; // Increment the count for each node
         temp = temp->next; // Move to the next node
    }
    return count;  // Return the total count of nodes (students)
}
/********************************************************************************************************************* */
/* 8-check if the student is exist in the list or not by using id

This function is implemented this way to efficiently traverse the linked list and check if a specific student ID exists.
It ensures that the function provides immediate feedback
if the student ID is found and handles the case where the student ID is not found by providing appropriate feedback.*/
bool SDB_IsIdExist (uint32 id)
{
    // Initialize a pointer to traverse the list starting from the head node
    Node *temp = start;
    // Traverse the linked list to find the node (student) with the given ID
    while(temp!=NULL)
    {
        // Check if the current node's student ID matches the given ID
        if(temp->data.Student_ID==id)
        {
            return TRUE; // Return TRUE if the student ID exists in the list
        }  
        temp = temp->next; // Move to the next node
    }
    // Print a message if the student ID is not found
    printf("Sorry this student  is not exist in list\n");
    return FALSE;  //Return FaLSE if the student ID does not exist in the list
}
/********************************************************************************************************************* */
 




