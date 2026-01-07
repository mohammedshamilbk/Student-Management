#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure definition
typedef struct student {
    char user[100];
    int password;
    char rollno[50];
    char school_name[100];
    char teacher_name[100];
    char full_name[100];
    char date_of_birth[15];
    char parent_name[100];
    char place[100];
    char subjects[100];
    char marks_of_subjects[20];
} std;

// Function declarations
int main();
int option_select();
int sign_up();
int login();
int teacher();
int student(char username[100]);
int other();
int check_password(char username[50], char password[15], int op, char path[50]);
void file_creation(FILE *file1, char path[50], char user[100]);
void clear_input_buffer();

// Helper function to clear input buffer
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Main function
int main() {
    printf("\n===========================================\n");
    printf("WELCOME TO SCHOOL MANAGEMENT SYSTEM\n");
    printf("===========================================\n");
    printf("Choose an option:\n");
    printf("  1. Login\n");
    printf("  2. Sign Up\n");
    printf("  3. Exit\n");
    printf("Enter your choice: ");
    
    int ops;
    scanf("%d", &ops);
    clear_input_buffer();
    
    if (ops == 1) {
        login();
    } else if (ops == 2) {
        sign_up();
    } else if (ops == 3) {
        printf("\nThank you for using School Management System!\n");
        exit(0);
    } else {
        printf("\nInvalid option! Please try again.\n");
        main();
    }
    
    return 0;
}

// Function to select user category
int option_select() {
    printf("\nChoose required category:\n");
    printf("  1. Teacher\n");
    printf("  2. Student\n");
    printf("  3. Other\n");
    printf("Enter your choice: ");
    
    int op;
    scanf("%d", &op);
    clear_input_buffer();
    
    return op;
}

// Sign up function
int sign_up() {
    printf("\n===========================================\n");
    printf("            SIGN UP PAGE\n");
    printf("===========================================\n");
    
    char user[100];
    printf("Enter username: ");
    fgets(user, sizeof(user), stdin);
    user[strcspn(user, "\n")] = 0;
    
    int ops = option_select();
    FILE *file1;
    char path[200];
    
    if (ops == 1) {
        snprintf(path, sizeof(path), "users/teacher/%s.txt", user);
    } else if (ops == 2) {
        snprintf(path, sizeof(path), "users/student/%s.txt", user);
    } else if (ops == 3) {
        snprintf(path, sizeof(path), "users/other/%s.txt", user);
    } else {
        printf("\nInvalid option! Please try again.\n");
        return sign_up();
    }
    
    file1 = fopen(path, "r");
    file_creation(file1, path, user);
    
    return 0;
}

// File creation function
void file_creation(FILE *file1, char path[50], char user[100]) {
    if (file1 == NULL) {
        char password[50];
        
        printf("Enter password: ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = 0;
        
        file1 = fopen(path, "w");
        if (file1 == NULL) {
            printf("\nError: Could not create user file!\n");
            main();
            return;
        }
        
        fprintf(file1, "%s", password);
        fclose(file1);
        
        printf("\n*** YOUR ACCOUNT IS CREATED SUCCESSFULLY ***\n");
        main();
    } else {
        fclose(file1);
        printf("\nUser already exists! Please try another username.\n");
        main();
    }
}

// Login function
int login() {
    printf("\n===========================================\n");
    printf("             LOGIN PAGE\n");
    printf("===========================================\n");
    
    char username[50];
    char password[50];
    
    printf("Enter username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;
    
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;
    
    int op = option_select();
    char path[200];
    
    if (op == 1) {
        snprintf(path, sizeof(path), "users/teacher/");
    } else if (op == 2) {
        snprintf(path, sizeof(path), "users/student/");
    } else if (op == 3) {
        snprintf(path, sizeof(path), "users/other/");
    } else {
        printf("\nInvalid option!\n");
        return main();
    }
    
    check_password(username, password, op, path);
    return 0;
}

// Password verification function
int check_password(char username[50], char password[15], int op, char path[50]) {
    char full_path[200];
    snprintf(full_path, sizeof(full_path), "%s%s.txt", path, username);
    
    FILE *file3 = fopen(full_path, "r");
    
    if (file3 == NULL) {
        printf("\nError: Username not found! Please try again.\n");
        fclose(file3);
        main();
        return -1;
    }
    
    char pass_origin[50];
    fgets(pass_origin, sizeof(pass_origin), file3);
    pass_origin[strcspn(pass_origin, "\n")] = 0;
    fclose(file3);
    
    if (strcmp(password, pass_origin) == 0) {
        printf("\n*** LOGIN SUCCESSFUL ***\n");
        
        if (op == 1) {
            teacher();
        } else if (op == 2) {
            student(username);
        } else if (op == 3) {
            other();
        }
    } else {
        printf("\nWrong password! Please try again.\n");
        login();
    }
    
    return 0;
}

// Teacher function
int teacher() {
    printf("\n===========================================\n");
    printf("           TEACHER PAGE\n");
    printf("===========================================\n");
    
    std s1;
    char path[200];
    
    printf("Enter student name: ");
    fgets(s1.full_name, sizeof(s1.full_name), stdin);
    s1.full_name[strcspn(s1.full_name, "\n")] = 0;
    
    printf("Enter Parent name: ");
    fgets(s1.parent_name, sizeof(s1.parent_name), stdin);
    s1.parent_name[strcspn(s1.parent_name, "\n")] = 0;
    
    printf("Enter Place: ");
    fgets(s1.place, sizeof(s1.place), stdin);
    s1.place[strcspn(s1.place, "\n")] = 0;
    
    printf("Enter Date of Birth (DD/MM/YYYY): ");
    fgets(s1.date_of_birth, sizeof(s1.date_of_birth), stdin);
    s1.date_of_birth[strcspn(s1.date_of_birth, "\n")] = 0;
    
    printf("Enter School name: ");
    fgets(s1.school_name, sizeof(s1.school_name), stdin);
    s1.school_name[strcspn(s1.school_name, "\n")] = 0;
    
    printf("Enter Roll no: ");
    fgets(s1.rollno, sizeof(s1.rollno), stdin);
    s1.rollno[strcspn(s1.rollno, "\n")] = 0;
    
    printf("Enter Subject: ");
    fgets(s1.subjects, sizeof(s1.subjects), stdin);
    s1.subjects[strcspn(s1.subjects, "\n")] = 0;
    
    printf("Enter Marks: ");
    fgets(s1.marks_of_subjects, sizeof(s1.marks_of_subjects), stdin);
    s1.marks_of_subjects[strcspn(s1.marks_of_subjects, "\n")] = 0;
    
    // Create Marks directory if it doesn't exist (may need system call)
    snprintf(path, sizeof(path), "Marks/%s.txt", s1.full_name);
    
    FILE *file = fopen(path, "a");
    if (file == NULL) {
        printf("\nError: Could not open file %s\n", path);
        return -1;
    }
    
    fprintf(file, "\n-----------------------------------------\n");
    fprintf(file, "Student Name: %s\n", s1.full_name);
    fprintf(file, "Date of Birth: %s\n", s1.date_of_birth);
    fprintf(file, "Parent's Name: %s\n", s1.parent_name);
    fprintf(file, "Place: %s\n", s1.place);
    fprintf(file, "School: %s\n", s1.school_name);
    fprintf(file, "Roll No: %s\n", s1.rollno);
    fprintf(file, "Subject: %s\n", s1.subjects);
    fprintf(file, "Marks: %s\n", s1.marks_of_subjects);
    fprintf(file, "-----------------------------------------\n");
    
    fclose(file);
    
    printf("\n*** Student record saved successfully! ***\n");
    
    printf("\nPress Enter to continue...");
    getchar();
    main();
    
    return 0;
}

// Student function
int student(char username[100]) {
    printf("\n===========================================\n");
    printf("           STUDENT PAGE\n");
    printf("===========================================\n");
    
    char name[100];
    char path[200];
    
    printf("Enter your name to view records: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;
    
    snprintf(path, sizeof(path), "Marks/%s.txt", name);
    
    FILE *file0 = fopen(path, "r");
    
    if (file0 == NULL) {
        printf("\nError: Could not find records for '%s'\n", name);
        printf("Make sure the name matches exactly as entered by teacher.\n");
        fclose(file0);
        main();
        return -1;
    }
    
    printf("\n*** STUDENT DETAILS ***\n");
    
    char ch;
    while ((ch = fgetc(file0)) != EOF) {
        printf("%c", ch);
    }
    
    fclose(file0);
    
    printf("\n\nPress Enter to continue...");
    getchar();
    main();
    
    return 0;
}

// Other function
int other() {
    printf("\n===========================================\n");
    printf("           OTHER PAGE\n");
    printf("===========================================\n");
    printf("This section is under development.\n");
    
    printf("\nPress Enter to continue...");
    getchar();
    main();
    
    return 0;
}