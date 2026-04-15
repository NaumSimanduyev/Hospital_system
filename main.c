#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define Max_Docs 100 //Numbers for maximum doctors

// Data Structure part
typedef struct {
    int id;
    char name[50];
    char spec[50];
    char contact[20];
    char ava[50];
} Doctor;

typedef struct{
    char name[100];
    int age;
    int cont;
    char **dis;
    int countdis;
    int id;
    Doctor Doctor;

}Patient;

typedef struct {
    Patient patients;
    float amount;
    bool paid; 
} Billing;

Doctor *doctors = NULL;
int count_doc=0;
int count_bill=0;
Billing bills[100];// potom pomenyat na rashireniye po x2

// Helper function to remove the extra newline character from fgets
void clean_newline(char *str) {
    str[strcspn(str, "\n")] = 0;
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
    doctors[count_doc].id = count_doc+1;
    printf("Enter Name: ");
    getchar(); // Clear the \n character left from the previous input
    fgets(doctors[count_doc].name, 50, stdin);
    clean_newline(doctors[count_doc].name);
    printf("Enter Specialization: ");
    fgets(doctors[count_doc].spec, 50, stdin);
    clean_newline(doctors[count_doc].spec);
    printf("Enter Contact: ");
    fgets(doctors[count_doc].contact, 20, stdin);
    clean_newline(doctors[count_doc].contact);
    printf("Enter Availability: ");
    fgets(doctors[count_doc].ava, 50, stdin);
    clean_newline(doctors[count_doc].ava);
    count_doc++;
    printf("Doctor registered successfully!\n");
}

// Showing all records in the list
void display_docs() {
    if (count_doc == 0) {
        printf("\nThe list is empty! (-_-)\n");
        return;
    }
    printf("\n%-5s %-20s %-20s %-15s %-15s\n", "ID", "Name", "Specialization", "Contact", "Availability");
    printf("--------------------------------------------------------------------------------------\n");
    for (int i=0; i<count_doc; i++) {
        printf("%-5d %-20s %-20s %-15s %-15s\n", 
               doctors[i].id, doctors[i].name, doctors[i].spec, doctors[i].contact, doctors[i].ava);
    }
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
            printf("ID: %d | Name: %s | Spec: %s | Ava: %s\n", 
                   doctors[i].id, doctors[i].name, doctors[i].spec, doctors[i].ava);
        }
    }
}

// Updating data for already registered doctors
void update_doc() {
    int id, found = 0;
    printf("\nEnter Doctor ID to update: ");
    scanf("%d", &id);
    getchar();
    for (int i=0; i<count_doc; i++) {
        if (doctors[i].id == id) {
            found = 1;
            printf("Updating record for Dr. %s\n", doctors[i].name);
            printf("Enter New Specialization: ");
            fgets(doctors[i].spec, 50, stdin);
            clean_newline(doctors[i].spec);
            printf("Enter New Contact: ");
            fgets(doctors[i].contact, 20, stdin);
            clean_newline(doctors[i].contact);
            printf("Enter New Availability: ");
            fgets(doctors[i].ava, 50, stdin);
            clean_newline(doctors[i].ava);
            printf("\nRecord updated successfully!\n");
            break;
        }
    }
    if (!found) printf("Doctor with ID %d not found!\n", id);
}

// Menu
void Menu() {
    int choice;
    do {
        printf("\n#=*= DOCTOR MANAGEMENT SYSTEM =*=#\n");
        printf("1. Add Doctor\n");
        printf("2. View All Doctors\n");
        printf("3. Search Doctor\n");
        printf("4. Update Doctor\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { // With this one we don't let endless loop if user write smth else like text etc. 
            while(getchar() != '\n'); 
            printf("%s", "Enter only 1, 2, 3, 4 or 5 !");
            continue;
        }
        getchar();
        switch (choice) {
            case 1: add_doc(); break;
            case 2: display_docs(); break;
            case 3: search_doc(); break;
            case 4: update_doc(); break;
            case 5: 
                printf("Exiting... Memory freed.\n");
                free(doctors);

                break;
            default: printf("Just press 1 to 5!\n");
        }
    } while (choice != 5);
}


Patient patients[5] = {0}; 
int count_pat = 0;

/*Write id as a global variable*/
void regist(Patient patients[],int num){
    for(int i=count_pat;i<num+count_pat;i++){
        patients[i].dis = NULL;
        patients[i].countdis = 0;//forget to write them (garbage value )
        printf("Enter the name of patient: ");
        fgets(patients[i].name,sizeof(patients[i].name),stdin);
        patients[i].name[strlen(patients[i].name)-1]='\0';

        
        printf("Enter the age of patient: ");
        scanf("%d",&patients[i].age);

        printf("Enter the contact number: ");
        scanf("%d",&patients[i].cont);

        
        
        getchar();
        printf("Enter the doctor's name of patient: ");
        fgets(patients[i].Doctor.name,sizeof(patients[i].Doctor.name),stdin);
        patients[i].Doctor.name[strlen(patients[i].Doctor.name)-1]='\0';
        patients[i].id=i+1;
    }
    count_pat += num;
} //accicdentally confused its place and closed incorrectly

void retrieve(Patient patients[],int id,int num){
    for (int i=0;i<num;i++){
        if(patients[i].id==id){
            printf("Patient's name :%s\n",patients[i].name);
            printf("Patient's age :%d\n",patients[i].age);
            printf("Patient's contact number :%d\n",patients[i].cont);
            printf("Patient's disease history: ");
            for (int j=0;j<patients[i].countdis;j++){
                printf("%s ",patients[i].dis[j]);
            }
            printf("\n");
            printf("Patient's doctor: %s\n",patients[i].Doctor.name);
        }
    }
}


typedef struct {
	int id_of_procedure;
	int price;
}Services;

Services arr[]={
{1,50},
{2,30},
{3,40}
};


void generate_bill(Billing *b, Patient *p,int bill_id[],Services arr[],int length_of_bill_id) {
    b->patients.id = p->id;
    float sum=0;
    for (int i = 0; i <length_of_bill_id ; i++) {
        for( int j=0;j<3;j++){
            if(arr[j].id_of_procedure==bill_id[i]){
                sum=sum+arr[j].price;
                break;
            }
	    }
    }
	b->amount =sum;
    bills[count_bill] = *b;
    count_bill++;

}


void pay_bill(Billing *b) {
    int sum_paid = 0;
    printf("Enter sum paid: ");
    scanf("%d", &sum_paid);
    if (sum_paid >= b->amount){
        b->paid = true;
        if(sum_paid > b->amount){
            printf("Here is your change: %.2f\n", sum_paid-b->amount);
        }
    }
    else{
        printf("Entered amount of money is not enough, WE NEED MORE!\n");
        b->amount=b->amount-sum_paid;
        printf("Balance due: %.2f\n",b->amount);
        b->paid=false;
    }
    for (int i = 0; i < count_bill; i++) {
        if (bills[i].patients.id == b->patients.id) {
            bills[i] = *b;
            break;
        }
    }

    return;
}

void print_bill(Billing *b, Patient *p) {
    printf("Patient: %s\n", p->name);
    printf("Amount: %.2f\n", b->amount);
    printf("Status: %s\n", b->paid ? "Paid" : "Not Paid");
}



void generate_bill_rep(Patient patients[], int count_pat, Billing bills[]){
    FILE *file=fopen("report.txt","w");
    if (file==NULL){
        printf("Error occured while opening file!\n");
        return;
    }
    fprintf(file,"======Report======\n");
    for (int i=0;i<count_pat;i++){
        fprintf(file,"Patient ID: %d\n",patients[i].id);
        fprintf(file,"Name: %s\n",patients[i].name);
        fprintf(file,"Age: %d\n",patients[i].age);
        fprintf(file,"Contact Number: %d\n",patients[i].cont);
        fprintf(file,"Doctor: %s\n",patients[i].Doctor.name);
    
        fprintf(file,"Diseases: ");
        if (patients[i].dis != NULL && patients[i].countdis > 0) {
            for (int j = 0; j < patients[i].countdis; j++) {
                fprintf(file, "%s ", patients[i].dis[j]);
            }
        } else {
            fprintf(file, "No Diseases");
        }
    
    fprintf(file,"\n");
    for (int j=0;j<count_bill;j++){
        if (bills[j].patients.id==patients[i].id){
            fprintf(file,"Amount: %.2f\n",bills[j].amount);
            fprintf(file,"Current Status: %s\n",bills[j].paid ? "Paid" : "Not Paid");
        }
    }
    fprintf(file,"======================\n");
}

}

int main() {
    return 0;
}
