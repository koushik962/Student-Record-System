#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX 500

typedef struct
{
    int id;
    char name[50];
    float marks;
    int attendance;
} Student;

Student database[MAX];
int studentCount = 0;

/* -------------------------------------
   Function Prototypes
-------------------------------------- */
void menu();
void addStudent();
void displayAll();
void updateStudent();
void deleteStudent();
void searchStudent();
void saveToFile();
void loadFromFile();

/* -------------------------------------
   Main Entry Point
-------------------------------------- */
int main()
{
    loadFromFile();
    menu();
    return 0;
}

/* -------------------------------------
   Menu Navigation System
-------------------------------------- */
void menu()
{
    int choice;
    do
    {
        printf("\n         Student Record System         \n");
        printf("\n                                       \n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Update Student\n");
        printf("4. Delete Student\n");
        printf("5. Search Student\n");
        printf("6. Save and Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline from input

        switch(choice)
        {
        case 1:
            addStudent();
            break;
        case 2:
            displayAll();
            break;
        case 3:
            updateStudent();
            break;
        case 4:
            deleteStudent();
            break;
        case 5:
            searchStudent();
            break;
        case 6:
            saveToFile();
            printf("Saved. Goodbye!\n");
            break;
        default:
            printf("Invalid choice. Try again.\n");
        }
    }
    while (choice != 6);
}

/* -------------------------------------
   Add Student to Database
-------------------------------------- */
void addStudent()
{
    if (studentCount >= MAX)
    {
        printf("Database full.\n");
        return;
    }

    Student newStudent;
    printf("Enter ID: ");
    scanf("%d", &newStudent.id);
    getchar();

    printf("Enter Name: ");
    fgets(newStudent.name, sizeof(newStudent.name), stdin);
    strtok(newStudent.name, "\n");

    printf("Enter Marks: ");
    scanf("%f", &newStudent.marks);

    printf("Enter Attendance (%%): ");
    scanf("%d", &newStudent.attendance);

    database[studentCount++] = newStudent;
    printf("Student added successfully!\n");
}

/* -------------------------------------
   Display All Students
-------------------------------------- */
void displayAll()
{
    printf("\n--- All Students ---\n");
    for (int i = 0; i < studentCount; i++)
    {
        Student s = database[i];
        printf("ID: %d | Name: %s | Marks: %.2f | Attendance: %d%%\n",
               s.id, s.name, s.marks, s.attendance);
    }
}

/* -------------------------------------
   Update Student by ID
-------------------------------------- */
void updateStudent()
{
    int id, found = 0;
    printf("Enter student ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < studentCount; i++)
    {
        if (database[i].id == id)
        {
            printf("Updating student %s\n", database[i].name);
            printf("Enter new marks: ");
            scanf("%f", &database[i].marks);
            printf("Enter new attendance: ");
            scanf("%d", &database[i].attendance);
            found = 1;
            printf("Record updated.\n");
            break;
        }
    }

    if (!found)
        printf("Student not found.\n");
}

/* -------------------------------------
   Delete Student by ID
-------------------------------------- */
void deleteStudent()
{
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);
    bool found = false;

    for (int i = 0; i < studentCount; i++)
    {
        if (database[i].id == id)
        {
            for (int j = i; j < studentCount - 1; j++)
            {
                database[j] = database[j + 1];
            }
            studentCount--;
            found = true;
            printf("Student deleted.\n");
            break;
        }
    }

    if (!found)
        printf("Student not found.\n");
}

/* -------------------------------------
   Search Student by Name
-------------------------------------- */
void searchStudent()
{
    char name[50];
    printf("Enter name to search: ");
    getchar();
    fgets(name, sizeof(name), stdin);
    strtok(name, "\n");
    bool found = false;

    for (int i = 0; i < studentCount; i++)
    {
        if (strcmp(database[i].name, name) == 0)
        {
            printf("Found: ID=%d, Marks=%.2f, Attendance=%d%%\n",
                   database[i].id, database[i].marks, database[i].attendance);
            found = true;
            break;
        }
    }

    if (!found)
        printf("No student found with that name.\n");
}

/* -------------------------------------
   Save Database to File
-------------------------------------- */
void saveToFile()
{
    FILE *fp = fopen("students.dat", "wb");
    fwrite(&studentCount, sizeof(int), 1, fp);
    fwrite(database, sizeof(Student), studentCount, fp);
    fclose(fp);
}

/* -------------------------------------
   Load Database from File
-------------------------------------- */
void loadFromFile()
{
    FILE *fp = fopen("students.dat", "rb");
    if (fp != NULL)
    {
        fread(&studentCount, sizeof(int), 1, fp);
        fread(database, sizeof(Student), studentCount, fp);
        fclose(fp);
    }
}
/* -------------------------------------
   Sorting Functions
-------------------------------------- */
void sortByMarksAscending()
{
    for (int i = 0; i < studentCount - 1; i++)
    {
        for (int j = 0; j < studentCount - i - 1; j++)
        {
            if (database[j].marks > database[j + 1].marks)
            {
                Student temp = database[j];
                database[j] = database[j + 1];
                database[j + 1] = temp;
            }
        }
    }
    printf("Sorted by Marks (Ascending).\n");
}

void sortByAttendanceDescending()
{
    for (int i = 0; i < studentCount - 1; i++)
    {
        for (int j = 0; j < studentCount - i - 1; j++)
        {
            if (database[j].attendance < database[j + 1].attendance)
            {
                Student temp = database[j];
                database[j] = database[j + 1];
                database[j + 1] = temp;
            }
        }
    }
    printf("Sorted by Attendance (Descending).\n");
}

/* -------------------------------------
   Partial Name Search
-------------------------------------- */
void searchByPartialName()
{
    char term[50];
    printf("Enter partial name: ");
    getchar();
    fgets(term, sizeof(term), stdin);
    strtok(term, "\n");

    int found = 0;
    for (int i = 0; i < studentCount; i++)
    {
        if (strstr(database[i].name, term))
        {
            printf("Match: ID=%d | Name=%s | Marks=%.2f | Attendance=%d%%\n",
                   database[i].id, database[i].name, database[i].marks, database[i].attendance);
            found++;
        }
    }

    if (!found)
        printf("No matches found.\n");
}

/* -------------------------------------
   Performance Filters
-------------------------------------- */
void showTopScorers(float threshold)
{
    printf("\n--- Top Scorers (Above %.2f) ---\n", threshold);
    for (int i = 0; i < studentCount; i++)
    {
        if (database[i].marks >= threshold)
        {
            printf("ID=%d | Name=%s | Marks=%.2f | Attendance=%d%%\n",
                   database[i].id, database[i].name, database[i].marks, database[i].attendance);
        }
    }
}

void showLowAttendance(int minPercent)
{
    printf("\n--- Students with Attendance Below %d%% ---\n", minPercent);
    for (int i = 0; i < studentCount; i++)
    {
        if (database[i].attendance < minPercent)
        {
            printf("ID=%d | Name=%s | Marks=%.2f | Attendance=%d%%\n",
                   database[i].id, database[i].name, database[i].marks, database[i].attendance);
        }
    }
}
case 7:
sortByMarksAscending();
displayAll();
break;
case 8:
sortByAttendanceDescending();
displayAll();
break;
case 9:
searchByPartialName();
break;
case 10:
showTopScorers(80.0);
break;
case 11:
showLowAttendance(60);
break;
/* -------------------------------------
   Analytics: Performance Overview
-------------------------------------- */
void showPerformanceSummary()
{
    if (studentCount == 0)
    {
        printf("No data to analyze.\n");
        return;
    }

    float totalMarks = 0, highest = 0, lowest = 100;
    int topID = -1, lowID = -1;

    for (int i = 0; i < studentCount; i++)
    {
        float m = database[i].marks;
        totalMarks += m;
        if (m > highest)
        {
            highest = m;
            topID = i;
        }
        if (m < lowest)
        {
            lowest = m;
            lowID = i;
        }
    }

    float avg = totalMarks / studentCount;

    printf("\n    Performance Summary    \n");
    printf("Class Average: %.2f\n", avg);
    printf("Highest Score: %.2f by %s\n", highest, database[topID].name);
    printf("Lowest Score: %.2f by %s\n", lowest, database[lowID].name);
}

/* -------------------------------------
   Grade Distribution Report
-------------------------------------- */
void showGradeDistribution()
{
    int A = 0, B = 0, C = 0, D = 0, F = 0;

    for (int i = 0; i < studentCount; i++)
    {
        float m = database[i].marks;
        if (m >= 90) A++;
        else if (m >= 80) B++;
        else if (m >= 70) C++;
        else if (m >= 60) D++;
        else F++;
    }

    printf("\n   Grade Distribution    \n");
    printf("A (90–100): %d\n", A);
    printf("B (80–89): %d\n", B);
    printf("C (70–79): %d\n", C);
    printf("D (60–69): %d\n", D);
    printf("F (<60): %d\n", F);
}

/* -------------------------------------
   Attendance Analytics
-------------------------------------- */
void showAttendanceStats()
{
    int total = 0;
    float avg;

    for (int i = 0; i < studentCount; i++)
    {
        total += database[i].attendance;
    }

    avg = (float) total / studentCount;

    printf("\n    Attendance Summary    \n");
    printf("Average Attendance: %.2f%%\n", avg);
}

/* -------------------------------------
   Console-based Bar Chart (Simulation)
-------------------------------------- */
void displayAttendanceChart()
{
    printf("\n    Attendance Bar Chart    \n");

    for (int i = 0; i < studentCount; i++)
    {
        printf("%s | %3d%% | ", database[i].name, database[i].attendance);
        for (int j = 0; j < database[i].attendance / 2; j++)
        {
            printf("#");
        }
        printf("\n");
    }
}
case 12:
showPerformanceSummary();
break;
case 13:
showGradeDistribution();
break;
case 14:
showAttendanceStats();
break;
case 15:
displayAttendanceChart();
break;
typedef struct
{
    char username[30];
    char password[30];
    char role[10]; // "admin" or "guest"
} User;

#define MAX_USERS 20
User users[MAX_USERS];
int userCount = 0;
User currentUser;
bool loggedIn = false;
void loadUsers()
{
    FILE *fp = fopen("users.dat", "rb");
    if (fp != NULL)
    {
        fread(&userCount, sizeof(int), 1, fp);
        fread(users, sizeof(User), userCount, fp);
        fclose(fp);
    }
}

void saveUsers()
{
    FILE *fp = fopen("users.dat", "wb");
    fwrite(&userCount, sizeof(int), 1, fp);
    fwrite(users, sizeof(User), userCount, fp);
    fclose(fp);
}
void registerUser()
{
    if (userCount >= MAX_USERS)
    {
        printf("User limit reached.\n");
        return;
    }

    User u;
    printf("Enter new username: ");
    getchar();
    fgets(u.username, sizeof(u.username), stdin);
    strtok(u.username, "\n");

    printf("Enter password: ");
    fgets(u.password, sizeof(u.password), stdin);
    strtok(u.password, "\n");

    printf("Enter role (admin/guest): ");
    fgets(u.role, sizeof(u.role), stdin);
    strtok(u.role, "\n");

    users[userCount++] = u;
    saveUsers();
    printf("User registered successfully!\n");
}

bool loginUser()
{
    char name[30], pass[30];
    printf("Username: ");
    getchar();
    fgets(name, sizeof(name), stdin);
    strtok(name, "\n");

    printf("Password: ");
    fgets(pass, sizeof(pass), stdin);
    strtok(pass, "\n");

    for (int i = 0; i < userCount; i++)
    {
        if (strcmp(users[i].username, name) == 0 &&
                strcmp(users[i].password, pass) == 0)
        {
            currentUser = users[i];
            loggedIn = true;
            printf("Login successful. Role: %s\n", currentUser.role);
            return true;
        }
    }

    printf("Invalid credentials.\n");
    return false;
}
int main()
{
    loadUsers();
    loadFromFile();

    printf("\n    Welcome to the Student Record Suite    \n");
    printf("1. Login\n2. Register\nChoose: ");
    int opt;
    scanf("%d", &opt);

    if (opt == 2) registerUser();
    if (!loginUser()) return 0;

    menu(); // Only accessible after login
    return 0;
}
void adminOnlyFeature()
{
    if (strcmp(currentUser.role, "admin") != 0)
    {
        printf("Access denied. Admins only.\n");
        return;
    }
    // Admin-level code here
}
void xorEncrypt(char *text, int key)
{
    for (int i = 0; text[i] != '\0'; i++)ppppppp
    {
        text[i] ^= key;
    }
}
void registerUser()
{
    // ... previous code ...

    printf("Enter password: ");
    fgets(u.password, sizeof(u.password), stdin);
    strtok(u.password, "\n");

    xorEncrypt(u.password, 12); // Encrypt password with XOR key
    // ... rest of code ...
}
bool loginUser()
{
    // ... previous code ...

    for (int i = 0; i < userCount; i++)
    {
        char tempPass[30];
        strcpy(tempPass, users[i].password);
        xorEncrypt(tempPass, 12);  // Decrypt stored password

        if (strcmp(users[i].username, name) == 0 &&
                strcmp(tempPass, pass) == 0)
        {
            // ... rest of login logic ...
        }
    }
}
void encryptStudents(Student *list, int count, int key)
{
    for (int i = 0; i < count; i++)
    {
        xorEncrypt(list[i].name, key);
        list[i].marks = (float)((int)(list[i].marks * 100) ^ key) / 100;
        list[i].attendance ^= key;
    }
}
void saveToFile()
{
    encryptStudents(database, studentCount, 42);
    FILE *fp = fopen("students.dat", "wb");
    fwrite(&studentCount, sizeof(int), 1, fp);
    fwrite(database, sizeof(Student), studentCount, fp);
    fclose(fp);
    encryptStudents(database, studentCount, 42); // Decrypt back
}
void loadFromFile()
{
    FILE *fp = fopen("students.dat", "rb");
    if (fp != NULL)
    {
        fread(&studentCount, sizeof(int), 1, fp);
        fread(database, sizeof(Student), studentCount, fp);
        fclose(fp);
        encryptStudents(database, studentCount, 42); // Decrypt data
    }
}
void displayMainMenuGUI()
{
    system("clear"); // For Linux/macOS. Use system("cls") on Windows
    printf("                                        \n");
    printf("         STUDENT RECORD SYSTEM          \n");
    printf("                                        \n");
    printf("  1. Add Student                        \n");
    printf("  2. View All Students                  \n");
    printf("  3. Search Student                     \n");
    printf("  4. Analytics                          \n");
    printf("  5. Save and Exit                      \n");
    printf("                                        \n");
    printf("Enter your choice: ");
}
void showSuccess(const char *msg)
{
    printf("\033[0;32m[SUCCESS]\033[0m %s\n", msg); // Green text
}
void showError(const char *msg)
{
    printf("\033[0;31m[ERROR]\033[0m %s\n", msg); // Red text
}
#include <gtk/gtk.h>

void on_login_button_clicked(GtkWidget *widget, gpointer data)
{
    g_print("Login button pressed.\n");
}

int main(int argc, char *argv[])
{
    GtkWidget *window, *button;

    gtk_init(&argc, &argv);

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Login");
    gtk_window_set_default_size(GTK_WINDOW(window), 200, 100);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    button = gtk_button_new_with_label("Login");
    g_signal_connect(button, "clicked", G_CALLBACK(on_login_button_clicked), NULL);
    gtk_container_add(GTK_CONTAINER(window), button);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
