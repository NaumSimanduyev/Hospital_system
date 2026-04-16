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

Doctor *doctors = NULL;
int count_doc=0;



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

typedef struct{
    char name[100];
    int age;
    int cont;
    char **dis;
    int countdis;
    int id;
    Doctor Doctor;

}Patient;

Patient patients[5] = {0}; 
int count_pat = 0;

/*Write id as a global variable*/
void regist(Patient patients[],int num){
    printf("----------PATIENT REGISTRATION-----------\n\n");
    for(int i=0;i<num;i++){
        patients[i].dis = NULL;
        patients[i].countdis = 0;//forget to write them (garbage value )
        printf("PATIENT number %d\n\n",i+1);
        bool continue_pat=true;
        bool continue_doc=true;
        while(continue_pat){
            bool ischarpat=true;
            printf("Enter the name of patient: ");
            fgets(patients[i].name,sizeof(patients[i].name),stdin);
            patients[i].name[strlen(patients[i].name)-1]='\0';
            if (strlen(patients[i].name) == 0) {
                printf("Name cannot be empty!\n");
                continue;
            }
            for(int k=0;k<strlen(patients[i].name);k++){
                if (isdigit(patients[i].name[k])){
                    printf("Name can not contain digit!\n");
                    ischarpat=false;
                    break;
                  
            }

        }
        if(ischarpat){
                continue_pat=false;
            }
        }
        
        
        while (true) {
            printf("Enter the age of patient: ");
            if(scanf("%d",&patients[i].age)==1){
                if(getchar()!='\n'){
                    while (getchar()!='\n');
                }
                else{
                    break;
                }
            } 
            else{
                printf("Incorrect input! Try again.\n");
                while(getchar()!='\n');
        }
    }
        

       
        while(true){
            printf("Enter contact number: ");
            
            if(scanf("%d",&patients[i].cont)==1){
                if(getchar()!='\n'){
                    while (getchar()!='\n');
                }
                else{
                    break;
                }
            } 
            else{
                printf("Incorrect input! Try again.\n");
                while(getchar()!='\n');
        }
    }

        
        while(continue_doc){
            bool ischardoc=true;
            printf("Enter the doctor's name of patient: ");
            fgets(patients[i].Doctor.name,sizeof(patients[i].Doctor.name),stdin);
            patients[i].Doctor.name[strlen(patients[i].Doctor.name)-1]='\0';
            if (strlen(patients[i].Doctor.name) == 0) {
                printf("Name cannot be empty!\n");
                continue;
            }
            for(int k=0;k<strlen(patients[i].Doctor.name);k++){
                if (isdigit(patients[i].Doctor.name[k])){
                    printf("Name can not contain digit!\n");
                    ischardoc=false;
                    break;
                  
            }

        }
        if(ischardoc){
                continue_doc=false;
            }
        }
        patients[i].id=i+1;
        printf("\n");

    }
    count_pat += num;
} //accicdentally confused its place and closed incorrectly
    

void update (Patient patients[],int id,int num){
    for (int i=0;i<num;i++){
        if (id==patients[i].id){
            int choice;
            
            printf("\n1-name\n2-age\n3-contact number\n4-disease history\n5-doctor\nEnter what to change: ");
            scanf("%d",&choice);
            getchar();//forgot getchar

            switch(choice){
                case 1:
                    bool continue_pat=true;
                    while(continue_pat){
                        bool ischarpat=true;
                        printf("Enter the new name of patient: ");
                        fgets(patients[i].name,sizeof(patients[i].name),stdin);
                        patients[i].name[strlen(patients[i].name)-1]='\0';
                        if (strlen(patients[i].name) == 0) {
                            printf("Name cannot be empty!\n");
                            continue;
                        }
                        for(int k=0;k<strlen(patients[i].name);k++){
                            if (isdigit(patients[i].name[k])){
                                printf("Name can not contain digit!\n");
                                ischarpat=false;
                                break;
                            
                        }

                    }
                    if(ischarpat){
                            continue_pat=false;
                        }
                    }
                    break;
                case 2:
                    while (true) {
                    printf("Enter the new age of patient: ");
                    if(scanf("%d",&patients[i].age)==1){
                        if(getchar()!='\n'){
                            while (getchar()!='\n');
                        }
                        else{
                            break;
                        }
                    } 
                    else{
                        printf("Incorrect input! Try again.\n");
                        while(getchar()!='\n');
                }
            }
                    
                    break;
                case 3:
                    while(true){
                    printf("Enter new contact number: ");
                    
                    if(scanf("%d",&patients[i].cont)==1){
                        if(getchar()!='\n'){
                            while (getchar()!='\n');
                        }
                        else{
                            break;
                        }
                    } 
                    else{
                        printf("Incorrect input! Try again.\n");
                        while(getchar()!='\n');
                }
            }
                    break;
                case 4:
                    char tempdis[200];
                    printf("Enter the disease that you want to add: ");
                    fgets(tempdis,sizeof(tempdis),stdin);
                    patients[i].dis=realloc(patients[i].dis,(patients[i].countdis+1)*sizeof(char*));//forgot *
                    patients[i].dis[patients[i].countdis]=malloc((strlen(tempdis)+1)*sizeof(char));//forgot i in countdis and +1 in strlen
                
                    strcpy(patients[i].dis[patients[i].countdis], tempdis);
                    patients[i].countdis++;
                    break;
                case 5:
                    bool continue_doc=true;
                    while(continue_doc){
                    bool ischardoc=true;
                    printf("Enter the new doctor's name of patient: ");
                    fgets(patients[i].Doctor.name,sizeof(patients[i].Doctor.name),stdin);
                    patients[i].Doctor.name[strlen(patients[i].Doctor.name)-1]='\0';
                    if (strlen(patients[i].Doctor.name) == 0) {
                        printf("Name cannot be empty!\n");
                        continue;
                    }
                    for(int k=0;k<strlen(patients[i].Doctor.name);k++){
                        if (isdigit(patients[i].Doctor.name[k])){
                            printf("Name can not contain digit!\n");
                            ischardoc=false;
                            break;
                        
                    }

                }
                if(ischardoc){
                        continue_doc=false;
                    }
                }
                            // later to check if the doctor exists or not

                    }
                }
        else{
            printf("ID is not found");
        }
}
}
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
    Patient patients;
    float amount;
    bool paid; 
} Billing;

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
    b->paid = false; 
}

void pay_bill(Billing *b) {
    int sum_paid = 0;
    printf("Enter sum paid: ");
    scanf("%d", &sum_paid);
    if (sum_paid >= b->amount){
        b->paid = true;
        if(sum_paid > b->amount){
            printf("Here is your change: %.2f\n", b->amount - sum_paid);
        }
    }
    else{
        printf("Entered amount of money is not enough, WE NEED MORE!\n");
        b->amount=b->amount-sum_paid;
        printf("Balance due: %.2f\n",b->amount);
    }
    return;
}

void print_bill(Billing *b, Patient *p) {
    printf("Patient: %s\n", p->name);
    printf("Amount: %.2f\n", b->amount);
    printf("Status: %s\n", b->paid ? "Paid" : "Not Paid");
}

int main(void) {
    Menu();
    regist(patients, 2);

}
