#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "doctors.h"


Doctor *doctors = NULL;
int count_doc=0;
int next_id=1;

void display_docs() {
    if (count_doc == 0) {
        printf("\nThe list is empty! (-_-)\n");
        return;
    }
    printf("\n%-5s %-20s %-20s %-15s\n", "ID", "Name", "Specialization", "Contact");
    printf("--------------------------------------------------------------------------------\n");
    for (int i=0; i<count_doc; i++) {
        printf("%-5d %-20s %-20s %-15s\n", 
               doctors[i].id, doctors[i].name, doctors[i].spec, doctors[i].contact);
    }
}

void clean_newline(char *str) {
    str[strcspn(str, "\n")] = 0;
}

int letter_space(const char *str){
    int hasc=0; // We'll use "hasc" to see if we have at least one letter to avoid name/spec. that just contains spaces
    for (int i=0; str[i]!='\0'; i++){
        if (!isalpha(str[i]) && !isspace(str[i])) // It's wrong if name/spec contain anything except letter and spaces
            return 0;
        if (!isspace(str[i]))
            hasc=1; // We found at least one letter
    }
    return hasc; // If name/spec. hasn't any letter and contains just spaces, it returns 0
}

int number_space(const char *str){
    int hasd=0; // We'll use "hasd" to see if we have at least one number to avoid contact that just contains spaces
    for (int i=0; str[i]!='\0'; i++){
        if (!isdigit(str[i]) && !isspace(str[i])) // It's wrong if contact contain anything except number and spaces
            return 0;
        if (!isspace(str[i]))
            hasd=1; // We found at least one number
    }
    return hasd; // If contact hasn't any number and contains just spaces, it returns 0
}

// Adding new doctor
void add_doc() {
    // Increasing the memory for 1 extra doctor
    Doctor *temp = realloc(doctors, (count_doc+1) * sizeof(Doctor));
    if (temp == NULL) {
        printf("Memory error!\n");
        return;
    }
    doctors = temp;
    printf("\nAdd New Doctor\n");
    doctors[count_doc].id = next_id;
    next_id++;
    do{
        printf("Enter Name: ");
        fgets(doctors[count_doc].name, 50, stdin);
        clean_newline(doctors[count_doc].name);
        if(!letter_space(doctors[count_doc].name))
            printf("Name must contain only letters and spaces(at least 1 letter)\n");
    } while(!letter_space(doctors[count_doc].name));

    do{
        printf("Enter Specialization: ");
        fgets(doctors[count_doc].spec, 50, stdin);
        clean_newline(doctors[count_doc].spec);
        if(!letter_space(doctors[count_doc].spec))
            printf("Spacialization must contain only letters and spaces(at least 1 letter)\n");
    } while(!letter_space(doctors[count_doc].spec));

    do{
        printf("Enter Contact: ");
        fgets(doctors[count_doc].contact, 20, stdin);
        clean_newline(doctors[count_doc].contact);
        if(!number_space(doctors[count_doc].contact))
            printf("Contact must contain only numbers and spaces(at least 1 number)\n");
    } while(!number_space(doctors[count_doc].contact));
    count_doc++;
    printf("Doctor registered successfully!\n");
}



// Searching system for all registered doctors
void search_doc() {
    int choice;
    char query[50];
    if (count_doc == 0) {
        printf("\nNo records to search! (-_-)\n");
        return;
    }
    printf("\nSearch by: 1. Name  2. Specialization: ");
    scanf("%d", &choice);
    getchar();
    printf("Enter search term: ");
    fgets(query, 50, stdin);
    clean_newline(query);
    printf("\nSearch Results:\n");
    for (int i=0; i<count_doc; i++) {
        if ((choice == 1 && strstr(doctors[i].name, query)) || 
            (choice == 2 && strstr(doctors[i].spec, query))) {
            printf("ID: %d | Name: %s | Spec: %s\n", 
                   doctors[i].id, doctors[i].name, doctors[i].spec);
        }
    }
}

// Updating data for already registered doctors
void update_doc() {
    int id = 0; 
    int found = 0;
    printf("\nEnter Doctor ID to update: ");
    scanf("%d", &id);
    getchar();
    for (int i=0; i<count_doc; i++) {
        if (doctors[i].id == id) {
            found = 1;
            printf("Updating record for Dr. %s\n", doctors[i].name);
            printf("Enter New Specialization: ");
            fgets(doctors[i].spec, 50, stdin); // Add changing of age
            clean_newline(doctors[i].spec);
            printf("Enter New Contact: ");
            fgets(doctors[i].contact, 20, stdin);
            clean_newline(doctors[i].contact);
            printf("\nRecord updated successfully!\n");
            break;
        }
    }
    if (!found) printf("Doctor with ID %d not found!\n", id);
}

// Deleting a doctor from the list
void delete_doc(){
    int id=0, found = 0;
    Doctor *tmp;

    if (count_doc==0){
        printf("No records to delete! (-_-)\n");
        return;
    }
    while (1) {
        printf("Enter Doctor ID to delete:");

        if (scanf("%d", &id) != 1) {
            printf("Enter id in a proper format\n");
            while (getchar() != '\n');
            continue;
        }

        if (getchar() != '\n') {
            printf("Enter id in a proper format\n");
            while (getchar() != '\n');
            continue;
        }

    break;
    }
    for (int i=0; i<count_doc; i++){
        if(doctors[i].id == id){
            found=1;
            for(int j=i; j< count_doc-1; j++){
                doctors[j] = doctors[j+1];
            }
            count_doc--;
            if (count_doc == 0) {
                free(doctors);
                doctors = NULL;
            }
            else{
                tmp = realloc(doctors, count_doc* sizeof(Doctor));
                if (!tmp && count_doc > 0) {
                    printf("Memory error occurred.\n");
                    return;
                }
                doctors = tmp;
            }
            printf("Doctor deleted succesfully!\n");  
            break;
        }
    }
    if (!found)
        printf("Doctor with this ID %d not found!\n", id);
}

// Menu
void Menu_doc() {
    int choice;
    do {
        printf("\n#=*= DOCTOR MANAGEMENT SYSTEM =*=#\n");
        printf("1. Add Doctor\n");
        printf("2. View All Doctors\n");
        printf("3. Search Doctor\n");
        printf("4. Update Doctor\n");
        printf("5. Delete Doctor\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { // With this one we don't let endless loop if user write smth else like text etc. 
            while(getchar()!='\n'); 
            printf("%s", "Enter only 1, 2, 3, 4, 5 or 6!\n");
            continue;
        }
        getchar();
        switch (choice) {
            case 1: add_doc(); break;
            case 2: display_docs(); break;
            case 3: search_doc(); break;
            case 4: update_doc(); break;
            case 5: delete_doc(); break;
            case 6:
                printf("Exiting... Memory freed.\n");

                break;
            default: printf("Just press 1 to 6!\n");
        }
    } while (choice != 6);
}