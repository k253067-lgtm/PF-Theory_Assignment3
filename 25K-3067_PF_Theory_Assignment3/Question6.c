#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[100], batch[20], member[10], reg[11], dob[11], interest[10];
} Student;

Student *db = NULL;
int n = 0;

void load(const char *f) {
    FILE *p = fopen(f, "r");
    if (!p) return;
    
    while (1) {
        Student t;
        if (fscanf(p, "%d,%99[^,],%19[^,],%9[^,],%10[^,],%10[^,],%9[^\n]\n", 
            &t.id, t.name, t.batch, t.member, t.reg, t.dob, t.interest) != 7) break;
            
        db = (Student*)realloc(db, (n + 1) * sizeof(Student));
        db[n++] = t;
    }
    fclose(p);
}

void save(const char *f) {
    int i;
    FILE *p = fopen(f, "w");
    if (!p) return;
    
    for (i = 0; i < n; i++) {
        fprintf(p, "%d,%s,%s,%s,%s,%s,%s\n", 
            db[i].id, db[i].name, db[i].batch, db[i].member, db[i].reg, db[i].dob, db[i].interest);
    }
    fclose(p);
}

int exists(int id) {
    int i;
    for (i = 0; i < n; i++) {
        if (db[i].id == id) return 1;
    }
    return 0;
}

void add(const char *f) {
    Student s;
    printf("ID: ");
    scanf("%d", &s.id);
    if (exists(s.id)) {
        printf("Duplicate!\n");
        return;
    }
    getchar(); 
    
    printf("Name: ");
    fgets(s.name, 100, stdin);
    s.name[strcspn(s.name, "\n")] = 0;
    
    printf("Batch: ");
    scanf("%s", s.batch);
    printf("Membership: ");
    scanf("%s", s.member);
    printf("RegDate: ");
    scanf("%s", s.reg);
    printf("DOB: ");
    scanf("%s", s.dob);
    printf("Interest: ");
    scanf("%s", s.interest);
    
    db = (Student*)realloc(db, (n + 1) * sizeof(Student));
    db[n++] = s;
    save(f);
}

void upd(const char *f) {
    int id, i;
    printf("ID: ");
    scanf("%d", &id);
    
    for (i = 0; i < n; i++) {
        if (db[i].id == id) {
            printf("New batch: ");
            scanf("%s", db[i].batch);
            printf("New member: ");
            scanf("%s", db[i].member);
            save(f);
            return;
        }
    }
    printf("Not found\n");
}

void del(const char *f) {
    int id, i;
    printf("ID: ");
    scanf("%d", &id);
    
    for (i = 0; i < n; i++) {
        if (db[i].id == id) {
            db[i] = db[n - 1];
            n--;
            save(f);
            return;
        }
    }
    printf("Not found\n");
}

void view() {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d %s %s %s %s %s %s\n", 
            db[i].id, db[i].name, db[i].batch, db[i].member, db[i].reg, db[i].dob, db[i].interest);
    }
}

void report() {
    char b[20], t[10];
    int i;
    printf("Batch: ");
    scanf("%s", b);
    printf("Type: ");
    scanf("%s", t);
    
    for (i = 0; i < n; i++) {
        if (!strcmp(db[i].batch, b) && !strcmp(db[i].interest, t)) {
            printf("%d %s\n", db[i].id, db[i].name);
        }
    }
}

int main() {
    int c;
    load("members.txt");
    
    while (1) {
        printf("\n1 Add\n2 Update\n3 Delete\n4 View\n5 Report\n6 Exit\nChoice: ");
        scanf("%d", &c);
        
        if (c == 1) add("members.txt");
        else if (c == 2) upd("members.txt");
        else if (c == 3) del("members.txt");
        else if (c == 4) view();
        else if (c == 5) report();
        else if (c == 6) {
            save("members.txt");
            break;
        }
    }
    free(db);
    return 0;
}
