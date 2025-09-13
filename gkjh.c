#include <stdio.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int marks;
} STU;
typedef struct {
    int id;
    char name[50];
    int marks;
} PASSED;
void sort(STU s[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (s[j].id > s[j+1].id) {
                STU temp = s[j];
                s[j] = s[j+1];
                s[j+1] = temp;
            }
        }
    }
}
bool failorpass(STU s) {
    if(s.marks<=40){
        return false;
    }
    else{
        return true;
    }
}
int show(STU s[], int ken, PASSED p[]){
    int count = 0;
    for (int i = 0; i < ken; i++) {
        if(failorpass(s[i])==true)
        { 
            printf("ID: %d, NAME: %s, MARKS: %d\n", s[i].id, s[i].name, s[i].marks);
            if(failorpass(s[i])==true)
            {
                for (int o = 0; o < count; o++) {
                    p[o].id=s[i].id;
                    strcpy(p[o].name, s[i].name);
                    p[o].marks=s[i].marks;
                    count++;
                }
            }
        }
    }
    return count;
}
void compare(PASSED p[], int count)
{
    int a,b;
    printf("ENTER THE IDS OF STUDENTS YOU WANT TO COMPARE: ");
    scanf("%d %d",&a,&b);
    PASSED *stuA = NULL, *stuB = NULL;
    for (int i = 0; i < count; i++) {
        if (p[i].id == a) stuA = &p[i];
        if (p[i].id == b) stuB = &p[i];
    }
    if (stuA == NULL || stuB == NULL) {
        printf("One or both IDs not found.\n");
        return;
    }
    if (stuA->marks > stuB->marks) {
        printf("STUDENT WITH ID %d HAS MORE MARKS THAN STUDENT WITH ID %d\n", stuA->id, stuB->id);
    } else if (stuA->marks < stuB->marks) {
        printf("STUDENT WITH ID %d HAS MORE MARKS THAN STUDENT WITH ID %d\n", stuB->id, stuA->id);
    } else {
        printf("BOTH STUDENTS HAVE EQUAL MARKS\n");
    }
}

int main(){
    int ken,function,y=0;
    printf("NO OF STUDENTS NEEDED TO BE ADDED: ");
    scanf("%d", &ken);
    STU s[ken];
    for(int i=0; i<ken; i++){
        printf("ENTER THE DETAILS OF STUDENT %d\n", i+1);
        printf("ENTER THE ID: ");
        scanf("%d", &s[i].id);
        printf("ENTER THE NAME: ");
        scanf("%s", s[i].name);
        printf("ENTER THE MARKS: ");
        scanf("%d", &s[i].marks);
    }
    printf("DETAILS OF STUDENTS ARE AS FOLLOWS:\n");
    for(int i=0; i<ken; i++){
        printf("DETAILS OF STUDENT %d\n", i+1);
        printf("ID: %d\n", s[i].id);
        printf("NAME: %s\n", s[i].name);
        printf("MARKS: %d\n", s[i].marks);
    }
    int max_marks = s[0].marks;
    int min_marks = s[0].marks;
    for(int i=1; i<ken; i++){
        if(s[i].marks > max_marks){
            max_marks = s[i].marks;
        }
        if(s[i].marks < min_marks){
            min_marks = s[i].marks;
        }
    }
    printf("WHICH FUNCTION YOU WANT TO PERFORM:\n");
    printf("1. FIND MAXIMUM MARKS\n");
    printf("2. FIND MINIMUM MARKS\n");
    printf("3. FIND PASSING AND FAILING STUDENTS\n");
    printf("4. COMPARE THE MARKS OF STUDENTS( YOU MORON)");
    while(y==0){
        printf("ENTER YOUR CHOICE: ");
        scanf("%d", &function);
        if(function == 1){
            printf("MAXIMUM MARKS: %d\n", max_marks);
        }
        else if(function == 2){
                printf("MINIMUM MARKS: %d\n", min_marks);
            }
        else if(function == 3){
        printf("PASSING AND FAILING STUDENTS:\n");
        for(int i=0; i<ken; i++){
            if(s[i].marks >= 40){
                printf("STUDENT %d IS PASSING\n", s[i].id);
            }
            else{
                printf("STUDENT %d IS FAILING\n", s[i].id);
            }
        }
    }
        else if (function==4)
        {   
            PASSED p[ken];
            sort(s, ken);
            printf("STUDENTS SORTED BY ID:\n");
            for(int i=0; i<ken; i++){
                printf("ID: %d, NAME: %s, MARKS: %d\n", s[i].id, s[i].name, s[i].marks);
            }
            printf("now tell me whom you want to compare");
            int count= show(s, ken, p);
            compare(p, count);
        }
    printf("DO YOU WANT TO CONTINUE(0 = YES/1 = NO): ");
    scanf("%d", &y);
    }
}
