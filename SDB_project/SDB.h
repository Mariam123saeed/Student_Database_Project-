/***********************************************************************************************************************
 * ******************************************* Auther: Mariam Saeed  ***************************************************
 * ******************************************* Date  : 7/8/2024      ***************************************************
************************************************************************************************************************/

#ifndef  SDB_H_
#define  SDB_H_

#include "STD.h"

#define    MAX_STUDENTS     10  // Maximum number of students in the databas

// Define the structure for a student entry
typedef struct SimpleDb
{
 uint32 Student_ID;
 uint32 Student_year;
 uint32 Course1_ID;
 uint32 Course1_grade;
 uint32 Course2_ID;
 uint32 Course2_grade;
 uint32 Course3_ID;
 uint32 Course3_grade;
  
 
} student;
// Define the structure for a linked list node
typedef struct Node {
    student data;
    struct Node* next;
} Node;

/* 1- Description: check if the database is full or not.*/
bool SDB_IsFull ();
/* 2-Describtion: create new node*/
Node* createNode(student data);  
/* 3-Describtion: Add new student in your data base*/
bool SDB_AddEntry();
/* 4-Description: delete the student data with the given id.*/
void SDB_DeletEntry (uint32 id);
/* 5-Description: read a student entry with a given ID*/
bool SDB_ReadEntry (uint32 id);
/* 6-Description: gets the number of IDs*/
void SDB_GetList (uint8 * count, uint32 * list);
/* 7-Description: get how many students in your database have added */
uint8 SDB_GetUsedSize();
/* 8-Description: check if the student is exist in the list or not by using id*/
bool SDB_IsIdExist (uint32 id);


/* 9-Description: it has a super loop it will make your project until the user chose to exit */
void SDB_APP ();
/* 10-Description: it well takes the user choice and call the responding function for this choice.*/ 
void SDB_action (uint8 choice);

 
 
 
#endif
