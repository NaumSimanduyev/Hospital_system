#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "patients.h"
#include "doctors.h"

Patient *patients=NULL;
int count_pat=0;

void regist(int num){
    printf("----------PATIENT REGISTRATION-----------\n\n");
    for(int i=count_pat;i<num+count_pat;i++){
        patients[i].dis = NULL;
        patients[i].countdis = 0;
        patients[i].id = i + 1;
        printf("PATIENT number %d\n\n",i+1);
        bool continue_pat=true;
        bool continue_doc=true;
        while(continue_pat){
            bool ischarpat=true;
            printf("Enter the name of patient: ");
            fgets(patients[i].name,sizeof(patients[i].name),stdin);
            size_t len = strlen(patients[i].name);
            if (len > 0 && patients[i].name[len - 1] == '\n') {
                patients[i].name[len - 1] = '\0';
            }
            if (strlen(patients[i].name) == 0) {
                printf("Name cannot be empty!\n");
                continue;
            }
            for(int k=0;k<strlen(patients[i].name);k++){
                if(!((patients[i].name[k]>='A' && patients[i].name[k]<='Z')||(patients[i].name[k]>='a' && patients[i].name[k]<='z')||(patients[i].name[k]==' '))){
                    printf("Name can only contain letters!\n");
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
            if(scanf("%d",&patients[i].age)==1 && patients[i].age<300){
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

    while (true) {
        printf("Enter the gender of patient(M/F): ");
        scanf("%c", &patients[i].gender);
        if ((patients[i].gender != 'F')&&(patients[i].gender != 'M')) {
            printf("Incorrect input.\n");
            while (getchar() != '\n') {}
            continue;
        }
        if (getchar() != '\n') {
            printf("Incorrect input.\n");
            while (getchar() != '\n') {}
            continue;
        }
        break;
        
    }
        

       
        while(true){
            printf("Enter contact number: ");
            scanf("%19s",patients[i].cont);
            int iscont=1;
            for (int j=0;j<strlen(patients[i].cont);j++){
                if(!isdigit(patients[i].cont[j])){
                    
                    iscont=0;
                    break;
                }
            }
            if(iscont){
                break;
            }
            else{
                printf("Incorrect input! Try again.\n");
                while(getchar()!='\n');
            }
            
    }

        
        while(continue_doc){
            int t=0;
            printf("Enter the doctor's id: ");
            scanf ("%d",&patients[i].doc_id_struct);
            getchar();
            for(int k=0;k<count_doc;k++){
                if(patients[i].doc_id_struct==doctors[k].id){
                    patients[i].doc_id_struct=doctors[k].id;
                    t=1;
                }
            }
            if (count_doc==0){
                printf("No doctors available\n");
                continue_doc=false;
            }
            if(!t){
                printf("ID is not found\n");

            }
            else {
                continue_doc = false;           
            }

}   
    }
     count_pat+=num;
}

void update (int id){
    while (true){
        int i=0;
        for (i=0;i<count_pat;i++){
            if (id==patients[i].id){
                int choice;
                
                printf("\n1-name\n2-age\n3-contact number\n4-disease history\n5-doctor\nEnter what to change: ");
                scanf("%d",&choice);
                getchar();

                switch(choice){
                    case 1: 
                        bool continue_pat=true;
                        while(continue_pat){
                            bool ischarpat=true;
                            printf("Enter the new name of patient: ");
                            fgets(patients[i].name,sizeof(patients[i].name),stdin);
                            size_t len_name = strlen(patients[i].name);
                            if (len_name > 0 && patients[i].name[len_name - 1] == '\n') {
                                patients[i].name[len_name - 1] = '\0';
                            }
                            if (strlen(patients[i].name) == 0) {
                                printf("Name cannot be empty!\n");
                                continue;
                            }
                            for(int k=0;k<strlen(patients[i].name);k++){
                                if(!((patients[i].name[k]>='A' && patients[i].name[k]<='Z')||(patients[i].name[k]>='a' && patients[i].name[k]<='z'))){
                                    printf("Name can only contain letters!");
                                    ischarpat=false;
                                    break;
                                }
                            }                        
                            if (ischarpat) continue_pat = false;
                        }                            
                        break;
                      
            
            
            
            
                        
                    case 2:
                        while (true) {
                        printf("Enter the new age of patient: ");
                        if(scanf("%d",&patients[i].age)==1 && patients[i].age<300){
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
                            printf("Enter contact number: ");
                            scanf("%19s",patients[i].cont);
                            int iscont=1;
                            for (int j=0;j<strlen(patients[i].cont);j++){
                                if(!isdigit(patients[i].cont[j])){
                                    
                                    iscont=0;
                                    break;
                                }
                            }
                            if(iscont){
                                break;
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
                        size_t len = strlen(tempdis);
                        if (len > 0 && tempdis[strlen(tempdis)-1] == '\n') {
                            tempdis[len-1] = '\0';
                        }
                        char **temp = realloc(patients[i].dis, (patients[i].countdis + 1) * sizeof(char*));
                        if (!temp) {
                            printf("Memory error\n");
                            return;
                        }
                        patients[i].dis = temp;
                        patients[i].dis[patients[i].countdis]=malloc((strlen(tempdis)+1)*sizeof(char));//forgot i in countdis and +1 in strlen
                        if (patients[i].dis[patients[i].countdis]==NULL) {
                            printf("Memory allocation error\n");
                            return;
                        }
                        strcpy(patients[i].dis[patients[i].countdis], tempdis);
                        patients[i].countdis++;
                        
                        break;
                     case 5: {
                        bool continue_doc=true;
                        while(continue_doc){
                            
                            int t=0;
                            printf("Enter the doctor's id: ");
                            scanf("%d",&patients[i].doc_id_struct);
                            getchar();
                            for(int k=0;k<count_doc;k++){
                                if(patients[i].doc_id_struct==doctors[k].id){
                                    patients[i].doc_id_struct=doctors[k].id;
                                    t=1;
                                }
                            }
                            if(!t){
                                printf("id is not found, try again: ");
                            }
                            else{
                                continue_doc=false;
                            }
                        }                    
                        break;
                    }                        
                }                            
                break;                      
            }                                
        }                                    
        if(i == count_pat){
            printf("ID not found! Try again: ");
            scanf("%d", &id);
            getchar();
        }
        else {
            break;                           
        }
    }                                       
}                                               
                
        
void retrieve_all(){
    printf("\n%-5s %-20s %-5s %-6s %-15s %-20s %-20s\n", "ID", "Name", "Age", "Gender", "Contact", "Doctor", "Disease");
    printf("-----------------------------------------------------------------------------------------------\n");
    for(int i=0;i<count_pat;i++){
        int found_doc = 0;

        
        printf("%-5d %-20s %-5d %-6c %-15s ", patients[i].id,patients[i].name,patients[i].age,patients[i].gender,patients[i].cont);      


        for (int k = 0; k < count_doc; k++) {
            if (patients[i].doc_id_struct == doctors[k].id) {
                printf("%-21s", doctors[k].name);
                found_doc = 1;
                break;
            }
        }

        if (!found_doc) {
            printf("%-21s", "No doctor");
        }

        if (patients[i].countdis > 0) {
            for (int d = 0; d < patients[i].countdis; d++) {
                printf("%s%s", patients[i].dis[d], (d < patients[i].countdis - 1) ? ", " : "");
            }
        } else {
            printf("%-20s", "None");
        }

        printf("\n");
}


    
}
void retrieve(int id){
    int found = 0;
    int found_doc_id=0;

    
    for (int i=0; i<count_pat; i++){
        if (patients[i].id == id){
            found=1;
            printf("\n%-5s %-20s %-5s %-6s %-15s %-20s %-20s\n", 
           "ID", "Name", "Age", "Gender", "Contact", "Doctor", "Disease");
            printf("--------------------------------------------------------------------------------------------\n");

            printf("%-5d %-20s %-5d %-6c %-15s ", patients[i].id,patients[i].name,patients[i].age,patients[i].gender,patients[i].cont);      

            int found_doc = 0;

        for (int k = 0; k < count_doc; k++) {
            if (patients[i].doc_id_struct == doctors[k].id) {
                printf("%-21s", doctors[k].name);
                found_doc = 1;
                break;
            }
        }

        if (!found_doc) {
            printf("%-21s", "No doctor");
        }

        if (patients[i].countdis > 0) {
            for (int d = 0; d < patients[i].countdis; d++) {
                printf("%s%s", patients[i].dis[d], (d < patients[i].countdis - 1) ? ", " : "");
            }
        } else {
            printf("%-20s", "None");
        }
        
        printf("\n");  
        }
    }

    if (!found) {
    printf("Patient not found\n");
    }
}

void Menu_patient(){
    int choice;
    int num;
    int id;
    do{
        printf("\n#=*= PATIENT MANAGEMENT =*=#\n");
        printf("1. Register Patients\n");
        printf("2. View Patient\n");
        printf("3. Search Patient by ID\n");
        printf("4. Update Patient\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); 
            printf("%s", "Enter only 1, 2, 3, 4 or 5!");
            continue;
        }
        getchar();
        switch(choice){
            case 1:
                while(1){
                    printf("Enter the number of people that you want to register: ");
                    if (scanf("%d",&num) != 1) {
                        while(getchar()!='\n');
                        printf("Write a valid number!\n");
                        continue;
                    }
                    getchar();
                    Patient *temp = realloc(patients, (count_pat + num) * sizeof(Patient));
                    if (!temp) {
                        printf("Memory error!\n");
                        return;
                    }
                    patients = temp;
                    regist(num);
                    break;
                }
                
                break;
            case 2:
                retrieve_all();
                break;
            case 3:
                while(1){
                    printf("Enter patient's ID:");
                    if (scanf("%d",&id) != 1) {
                        while(getchar()!='\n');
                        printf("Enter a valid patient's ID!\n");
                        continue;
                    }
                    getchar();
                    int found_pat=0;
                    for(int i=0;i<count_pat;i++){
                        if(patients[i].id == id){
                            found_pat=1;
                            break;
                        }
                    }
                    if(!found_pat){
                        printf("Enter a valid patient's ID\n");
                    }
                    else break;
                }
                retrieve(id);
                break;
            case 4:
                while(1){
                    printf("Enter patient's ID:");
                    if (scanf("%d",&id) != 1) {
                        while(getchar()!='\n');
                        printf("Enter a valid patient's ID!\n");
                        continue;
                    }
                    getchar();
                    int found_pat=0;
                    for(int i=0;i<count_pat;i++){
                        if(patients[i].id == id){
                            found_pat=1;
                            break;
                        }
                    }
                    if(!found_pat){
                        printf("Enter a valid patient's ID\n");
                    }
                    else break;
                }
                update(id);
                break;
            case 5:
                printf("Exiting... \n");
                break;
            default:
                printf("Just press 1 to 5!\n");
        }
    } while(choice!=5);
}

void free_dis() {
    for (int i = 0; i < count_pat; i++) {
        for (int j = 0; j < patients[i].countdis; j++) {
            free(patients[i].dis[j]);
            patients[i].dis[j] = NULL;
        }
        free(patients[i].dis);
        patients[i].dis = NULL;
    }
} 