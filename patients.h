#ifndef patients_h
#define patients_h

typedef struct{
    char name[100];
    int age;
    char cont[20];
    char **dis;
    int countdis;
    int id;
    int doc_id_struct;
    char gender;
}Patient;

extern Patient *patients;
extern int count_pat;

void retrieve(int id);
void retrieve_all();
void regist(int num);
void update (int id);
void Menu_patient();
void free_dis();

#endif