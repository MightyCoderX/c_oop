#include <stddef.h>
#include <stdio.h>
#include <string.h>

// foreach (Student s of students)
#define foreach(type, ident, arr)                                                                  \
    type ident = arr[0];                                                                           \
    for(size_t i = 0; i < sizeof(arr) / sizeof(arr[0]); i++, ident = arr[i])

typedef struct {
    void (*print)(void*);
} Object;

typedef struct {
    Object obj;
    char first_name[64];
    char last_name[64];
    int age;
} Person;

typedef struct {
    Person person;
    char course[32];
} Professor;

typedef struct {
    Person person;
    char major[32];
    unsigned short year : 3;
} Student;

void print_person(void* obj) {
    Person* p_person = obj;
    printf("Name: %s %s\n", p_person->first_name, p_person->last_name);
    printf("Age: %d\n", p_person->age);
}

Person person_new(const char* first_name, const char* last_name, int age) {
    Person person;
    strcpy(person.first_name, first_name);
    strcpy(person.last_name, last_name);
    person.age = age;
    person.obj.print = print_person;
    return person;
}

void print_professor(void* obj) {
    Professor* p_prof = obj;
    print_person((Person*)p_prof);
    printf("Course: %s\n", p_prof->course);
}

Professor professor_new(
    const char* first_name, const char* last_name, int age, const char* course) {
    Person person = person_new(first_name, last_name, age);
    Professor prof;
    prof.person = person;
    prof.person.obj.print = print_professor;
    strcpy(prof.course, course);

    return prof;
}

void print_student(void* obj) {
    Student* stud = obj;
    print_person((Person*)stud);
    printf("Major: %s\n", stud->major);
    printf("Year: %d\n", stud->year);
}

Student student_new(
    const char* first_name, const char* last_name, int age, const char* major, short year) {
    Person person = person_new(first_name, last_name, age);
    Student stud;
    stud.person = person;
    stud.person.obj.print = print_student;
    strcpy(stud.major, major);
    stud.year = year;
    return stud;
}

void print_obj(void* obj) {
    Object* p = (Object*)obj;
    p->print(obj);
}

int main(void) {
    Professor prof1 = professor_new("Mark", "Strange", 60, "Calculus 1");
    Student stud1 = student_new("Jon", "Doe", 20, "Computer Science", 1);
    Student stud2 = student_new("Jane", "Doe", 21, "Computer Science", 2);

    Person* people[3];

    people[0] = (Person*)&prof1;
    people[1] = (Person*)&stud1;
    people[2] = (Person*)&stud2;

    foreach(Person*, p, people) {
        print_obj(p);
        printf("\n");
    }

    return 0;
}
