#ifndef doctors_h
#define doctors_h

typedef struct {
    int id;
    char name[50];
    char spec[50];
    char contact[20];
} Doctor;

extern Doctor *doctors;
extern int count_doc;
extern int next_id;

void display_docs();
void clean_newline(char *str);
int letter_space(const char *str);
int number_space(const char *str);
void add_doc();
void search_doc();
void update_doc();
void delete_doc();
void Menu_doc();

#endif