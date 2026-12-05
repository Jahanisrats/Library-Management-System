#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 1000
#define LEN 100

// Structures

struct Member
{
    long long id;
    int role;
    char name[LEN];
    char phone[30];
    char email[LEN];
    char department[LEN];
    char username[LEN];
    char password[LEN];
};

struct Category
{
    char name[LEN];
    int capacity;
};

struct Book
{
    char name[LEN];
    char author[LEN];
    char genre[LEN];
    char rack[LEN];
    char shelf[LEN];
    int copies;
};

struct Card
{
    long long memberId;
    char cardNumber[30];
    int active;
    long long issueDate;
};

struct Request
{
    int id;
    long long memberId;
    char book[LEN];
    char author[LEN];
    int status;
    long long dueDate;
    long long returnDate;
};

// Global Arrays

struct Member members[MAX];
struct Category authors[MAX];
struct Category racks[MAX];
struct Category genres[MAX];
struct Book books[MAX];
struct Card cards[MAX];
struct Request requests[MAX];

int nm = 0, na = 0, nr = 0;
int ng = 0, nb = 0, nc = 0, nq = 0;

char statusName[6][20] =
{
    "PENDING",
    "APPROVED",
    "REJECTED",
    "CANCELLED",
    "BORROWED",
    "RETURNED"
};

// Input Functions

void textInput(char message[], char value[], int size)
{
    int ch;

    while (1)
    {
        printf("%s", message);

        if (fgets(value, size, stdin) == NULL)
            exit(0);

        if (strchr(value, '\n') == NULL)
        {
            while ((ch = getchar()) != '\n' && ch != EOF);
        }

        value[strcspn(value, "\r\n")] = '\0';

        if (strlen(value) > 0 && strchr(value, '|') == NULL)
            break;

        printf("Invalid Input!\n");
    }
}

long long number(char message[])
{
    char text[50], extra;
    long long n;

    while (1)
    {
        textInput(message, text, 50);

        if (sscanf(text, "%lld %c", &n, &extra) == 1
            && n >= 0 && n <= 99999999999LL)
        {
            return n;
        }

        printf("Enter a valid number!\n");
    }
}

int smallNumber(char message[])
{
    long long n;

    do
    {
        n = number(message);

        if (n <= 1000000)
            return (int)n;

        printf("Number is too large!\n");

    } while (1);
}

// Search Functions

int findMember(long long id)
{
    int i;

    for (i = 0; i < nm; i++)
    {
        if (members[i].id == id)
            return i;
    }

    return -1;
}

int findCategory(struct Category list[],
                 int count, char name[])
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (strcmp(list[i].name, name) == 0)
            return i;
    }

    return -1;
}

int findBook(char name[], char author[])
{
    int i;

    for (i = 0; i < nb; i++)
    {
        if (strcmp(books[i].name, name) == 0 &&
            strcmp(books[i].author, author) == 0)
        {
            return i;
        }
    }

    return -1;
}

int findCard(long long memberId)
{
    int i;

    for (i = 0; i < nc; i++)
    {
        if (cards[i].memberId == memberId)
            return i;
    }

    return -1;
}

int findRequest(int id)
{
    int i;

    for (i = 0; i < nq; i++)
    {
        if (requests[i].id == id)
            return i;
    }

    return -1;
}

int activeCard(long long memberId)
{
    int i = findCard(memberId);

    if (i == -1)
        return 0;

    return cards[i].active;
}

// Save Member File

void saveMembers()
{
    FILE *fp;
    int i;

    fp = fopen("members.txt", "w");

    if (fp == NULL)
    {
        printf("Cannot save members.txt\n");
        return;
    }

    for (i = 0; i < nm; i++)
    {
        fprintf(fp,
                "%lld|%d|%s|%s|%s|%s|%s|%s\n",
                members[i].id,
                members[i].role,
                members[i].name,
                members[i].phone,
                members[i].email,
                members[i].department,
                members[i].username,
                members[i].password);
    }

    fclose(fp);
}

// Save Category Files

void saveCategories(char fileName[],
                    struct Category list[], int count)
{
    FILE *fp;
    int i;

    fp = fopen(fileName, "w");

    if (fp == NULL)
    {
        printf("Cannot save %s\n", fileName);
        return;
    }

    for (i = 0; i < count; i++)
    {
        fprintf(fp, "%s|%d\n",
                list[i].name,
                list[i].capacity);
    }

    fclose(fp);
}

// Save Book File

void saveBooks()
{
    FILE *fp;
    int i;

    fp = fopen("books.txt", "w");

    if (fp == NULL)
    {
        printf("Cannot save books.txt\n");
        return;
    }

    for (i = 0; i < nb; i++)
    {
        fprintf(fp, "%s|%s|%s|%s|%s|%d\n",
                books[i].name,
                books[i].author,
                books[i].genre,
                books[i].rack,
                books[i].shelf,
                books[i].copies);
    }

    fclose(fp);
}

// Save Library Card File

void saveCards()
{
    FILE *fp;
    int i;

    fp = fopen("library_cards.txt", "w");

    if (fp == NULL)
    {
        printf("Cannot save library_cards.txt\n");
        return;
    }

    for (i = 0; i < nc; i++)
    {
        fprintf(fp, "%lld|%s|%d|%lld\n",
                cards[i].memberId,
                cards[i].cardNumber,
                cards[i].active,
                cards[i].issueDate);
    }

    fclose(fp);
}

// Save Borrowing Request File

void saveRequests()
{
    FILE *fp;
    int i;

    fp = fopen("requests.txt", "w");

    if (fp == NULL)
    {
        printf("Cannot save requests.txt\n");
        return;
    }

    for (i = 0; i < nq; i++)
    {
        fprintf(fp, "%d|%lld|%s|%s|%s\n",
                requests[i].id,
                requests[i].memberId,
                requests[i].book,
                requests[i].author,
                statusName[requests[i].status]);
    }

    fclose(fp);
}

// Save Lending File

void saveLending()
{
    FILE *fp;
    int i;

    fp = fopen("lending.txt", "w");

    if (fp == NULL)
    {
        printf("Cannot save lending.txt\n");
        return;
    }

    for (i = 0; i < nq; i++)
    {
        if (requests[i].status == 4)
        {
            fprintf(fp, "%d|%lld|%s|%s|%lld\n",
                    requests[i].id,
                    requests[i].memberId,
                    requests[i].book,
                    requests[i].author,
                    requests[i].dueDate);
        }
    }

    fclose(fp);
}

// Save Return File

void saveReturns()
{
    FILE *fp;
    int i;

    fp = fopen("returns.txt", "w");

    if (fp == NULL)
    {
        printf("Cannot save returns.txt\n");
        return;
    }

    for (i = 0; i < nq; i++)
    {
        if (requests[i].status == 5)
        {
            fprintf(fp, "%d|%lld|%s|%s|%lld|%lld\n",
                    requests[i].id,
                    requests[i].memberId,
                    requests[i].book,
                    requests[i].author,
                    requests[i].dueDate,
                    requests[i].returnDate);
        }
    }

    fclose(fp);
}

// Save All Files

void saveData()
{
    saveMembers();

    saveCategories("authors.txt", authors, na);
    saveCategories("racks.txt", racks, nr);
    saveCategories("genres.txt", genres, ng);

    saveBooks();
    saveCards();
    saveRequests();
    saveLending();
    saveReturns();
}

// Load Member File

void loadMembers()
{
    FILE *fp;

    fp = fopen("members.txt", "r");

    if (fp == NULL)
        return;

    while (nm < MAX &&
           fscanf(fp,
           " %lld|%d|%99[^|\n]|%29[^|\n]|"
           "%99[^|\n]|%99[^|\n]|%99[^|\n]|%99[^\r\n]",
           &members[nm].id,
           &members[nm].role,
           members[nm].name,
           members[nm].phone,
           members[nm].email,
           members[nm].department,
           members[nm].username,
           members[nm].password) == 8)
    {
        nm++;
    }

    fclose(fp);
}

// Load Category Files

int loadCategories(char fileName[],
                   struct Category list[])
{
    FILE *fp;
    int count = 0;

    fp = fopen(fileName, "r");

    if (fp == NULL)
        return 0;

    while (count < MAX &&
           fscanf(fp, " %99[^|\n]|%d",
                  list[count].name,
                  &list[count].capacity) == 2)
    {
        count++;
    }

    fclose(fp);

    return count;
}

// Load Book File

void loadBooks()
{
    FILE *fp;

    fp = fopen("books.txt", "r");

    if (fp == NULL)
        return;

    while (nb < MAX &&
           fscanf(fp,
           " %99[^|\n]|%99[^|\n]|%99[^|\n]|"
           "%99[^|\n]|%99[^|\n]|%d",
           books[nb].name,
           books[nb].author,
           books[nb].genre,
           books[nb].rack,
           books[nb].shelf,
           &books[nb].copies) == 6)
    {
        nb++;
    }

    fclose(fp);
}

// Load Library Card File

void loadCards()
{
    FILE *fp;

    fp = fopen("library_cards.txt", "r");

    if (fp == NULL)
        return;

    while (nc < MAX &&
           fscanf(fp, " %lld|%29[^|\n]|%d|%lld",
                  &cards[nc].memberId,
                  cards[nc].cardNumber,
                  &cards[nc].active,
                  &cards[nc].issueDate) == 4)
    {
        nc++;
    }

    fclose(fp);
}

// Load Borrowing Request File

void loadRequests()
{
    FILE *fp;
    char status[20];
    int i;

    fp = fopen("requests.txt", "r");

    if (fp == NULL)
        return;

    while (nq < MAX &&
           fscanf(fp,
           " %d|%lld|%99[^|\n]|%99[^|\n]|%19[^\r\n]",
           &requests[nq].id,
           &requests[nq].memberId,
           requests[nq].book,
           requests[nq].author,
           status) == 5)
    {
        for (i = 0; i < 6; i++)
        {
            if (strcmp(status, statusName[i]) == 0)
                break;
        }

        if (i == 6)
            continue;

        requests[nq].status = i;
        requests[nq].dueDate = 0;
        requests[nq].returnDate = 0;

        nq++;
    }

    fclose(fp);
}

// Load Lending File

void loadLending()
{
    FILE *fp;
    int id, index;
    long long memberId, dueDate;
    char book[LEN], author[LEN];

    fp = fopen("lending.txt", "r");

    if (fp == NULL)
        return;

    while (fscanf(fp,
           " %d|%lld|%99[^|\n]|%99[^|\n]|%lld",
           &id, &memberId, book,
           author, &dueDate) == 5)
    {
        index = findRequest(id);

        if (index != -1 &&
            requests[index].memberId == memberId &&
            requests[index].status == 4)
        {
            requests[index].dueDate = dueDate;
        }
    }

    fclose(fp);
}

// Load Return File

void loadReturns()
{
    FILE *fp;
    int id, index;
    long long memberId, dueDate, returnDate;
    char book[LEN], author[LEN];

    fp = fopen("returns.txt", "r");

    if (fp == NULL)
        return;

    while (fscanf(fp,
           " %d|%lld|%99[^|\n]|%99[^|\n]|%lld|%lld",
           &id, &memberId, book, author,
           &dueDate, &returnDate) == 6)
    {
        index = findRequest(id);

        if (index != -1 &&
            requests[index].memberId == memberId &&
            requests[index].status == 5)
        {
            requests[index].dueDate = dueDate;
            requests[index].returnDate = returnDate;
        }
    }

    fclose(fp);
}

// Load All Files

void loadData()
{
    loadMembers();

    na = loadCategories("authors.txt", authors);
    nr = loadCategories("racks.txt", racks);
    ng = loadCategories("genres.txt", genres);

    loadBooks();
    loadCards();
    loadRequests();
    loadLending();
    loadReturns();
}

// Demo Data

void demoData()
{
    long long today = time(NULL);

    members[0] = (struct Member)
    {
        1001, 1, "Israt Jahan Suma",
        "01700000001", "suma@example.com",
        "CSE", "student", "1234"
    };

    members[1] = (struct Member)
    {
        1002, 1, "Tamanna Jahan",
        "01700000002", "tamanna@example.com",
        "CSE", "student2", "1234"
    };

    members[2] = (struct Member)
    {
        1003, 1, "Farha Ulfat Runa",
        "01700000003", "runa@example.com",
        "CSE", "student3", "1234"
    };

    members[3] = (struct Member)
    {
        2001, 2, "Demo Teacher",
        "01800000001", "teacher@example.com",
        "CSE", "teacher", "1234"
    };

    nm = 4;

    authors[0] = (struct Category){"P. K. Sinha", 0};
    authors[1] = (struct Category){"Robert C. Martin", 0};
    authors[2] = (struct Category){"Humayun Ahmed", 0};
    authors[3] = (struct Category){"E. Balagurusamy", 0};
    authors[4] = (struct Category){"Rabindranath Tagore", 0};

    na = 5;

    racks[0] = (struct Category){"Rack 101", 30};
    racks[1] = (struct Category){"Rack 102", 20};
    racks[2] = (struct Category){"Rack 103", 25};

    nr = 3;

    genres[0] = (struct Category){"Computer Science", 0};
    genres[1] = (struct Category){"Programming", 0};
    genres[2] = (struct Category){"Fiction", 0};
    genres[3] = (struct Category){"Literature", 0};

    ng = 4;

    books[0] = (struct Book)
    {
        "Computer Fundamentals",
        "P. K. Sinha",
        "Computer Science",
        "Rack 101", "A1", 5
    };

    books[1] = (struct Book)
    {
        "Clean Code",
        "Robert C. Martin",
        "Programming",
        "Rack 101", "A2", 4
    };

    books[2] = (struct Book)
    {
        "Nondito Noroke",
        "Humayun Ahmed",
        "Fiction",
        "Rack 102", "B1", 6
    };

    books[3] = (struct Book)
    {
        "Programming in ANSI C",
        "E. Balagurusamy",
        "Programming",
        "Rack 101", "A3", 8
    };

    books[4] = (struct Book)
    {
        "Gitanjali",
        "Rabindranath Tagore",
        "Literature",
        "Rack 103", "C1", 4
    };

    books[5] = (struct Book)
    {
        "Himu",
        "Humayun Ahmed",
        "Fiction",
        "Rack 102", "B2", 5
    };

    nb = 6;

    cards[0] = (struct Card)
    {
        1001, "LC1001", 1, today
    };

    cards[1] = (struct Card)
    {
        1002, "LC1002", 1, today
    };

    cards[2] = (struct Card)
    {
        1003, "LC1003", 1, today
    };

    cards[3] = (struct Card)
    {
        2001, "LC2001", 1, today
    };

    nc = 4;

    requests[0] = (struct Request)
    {
        501, 1001,
        "Computer Fundamentals",
        "P. K. Sinha", 0, 0, 0
    };

    requests[1] = (struct Request)
    {
        502, 2001,
        "Clean Code",
        "Robert C. Martin", 1, 0, 0
    };

    requests[2] = (struct Request)
    {
        503, 1001,
        "Programming in ANSI C",
        "E. Balagurusamy", 4,
        today + 3 * 86400LL, 0
    };

    requests[3] = (struct Request)
    {
        504, 2001,
        "Himu",
        "Humayun Ahmed", 4,
        today - 2 * 86400LL, 0
    };

    requests[4] = (struct Request)
    {
        505, 1001,
        "Gitanjali",
        "Rabindranath Tagore", 5,
        today - 86400LL,
        today - 2 * 86400LL
    };

    requests[5] = (struct Request)
    {
        506, 1002,
        "Nondito Noroke",
        "Humayun Ahmed", 2, 0, 0
    };

    requests[6] = (struct Request)
    {
        507, 1003,
        "Clean Code",
        "Robert C. Martin", 3, 0, 0
    };

    requests[7] = (struct Request)
    {
        508, 2001,
        "Computer Fundamentals",
        "P. K. Sinha", 0, 0, 0
    };

    requests[8] = (struct Request)
    {
        509, 1001,
        "Himu",
        "Humayun Ahmed", 4, today, 0
    };

    nq = 9;

    saveData();
}

// Display Date

void showDate(long long value)
{
    time_t date = (time_t)value;
    struct tm *t;

    if (value == 0)
    {
        printf("-");
        return;
    }

    t = localtime(&date);

    if (t != NULL)
    {
        printf("%02d-%02d-%d",
               t->tm_mday,
               t->tm_mon + 1,
               t->tm_year + 1900);
    }
}

// Available Book Copies

int availableCopies(int index)
{
    int i, used = 0;

    for (i = 0; i < nq; i++)
    {
        if (strcmp(requests[i].book,
                   books[index].name) == 0 &&
            strcmp(requests[i].author,
                   books[index].author) == 0)
        {
            if (requests[i].status == 1 ||
                requests[i].status == 4)
            {
                used++;
            }
        }
    }

    return books[index].copies - used;
}

// Rack Capacity

int rackUsed(char name[], int skip)
{
    int i, total = 0;

    for (i = 0; i < nb; i++)
    {
        if (i != skip &&
            strcmp(books[i].rack, name) == 0)
        {
            total += books[i].copies;
        }
    }

    return total;
}

// Display Member

void showMember(int i)
{
    printf("\n------------------------------\n");

    printf("Member ID  : %lld\n", members[i].id);
    printf("Name       : %s\n", members[i].name);
    printf("Phone      : %s\n", members[i].phone);
    printf("Email      : %s\n", members[i].email);
    printf("Department : %s\n", members[i].department);

    if (members[i].role == 1)
        printf("Member Type: Student\n");
    else
        printf("Member Type: Teacher\n");

    printf("------------------------------\n");
}

// Display Book

void showBook(int i)
{
    printf("\n------------------------------\n");

    printf("Book Name       : %s\n", books[i].name);
    printf("Author Name     : %s\n", books[i].author);
    printf("Genre           : %s\n", books[i].genre);
    printf("Rack            : %s\n", books[i].rack);
    printf("Shelf           : %s\n", books[i].shelf);
    printf("Total Copies    : %d\n", books[i].copies);
    printf("Available Copies: %d\n", availableCopies(i));

    if (availableCopies(i) > 0)
        printf("Status          : AVAILABLE\n");
    else
        printf("Status          : NOT AVAILABLE\n");

    printf("------------------------------\n");
}

void displayBooks()
{
    int i;

    for (i = 0; i < nb; i++)
        showBook(i);

    printf("Total Book Titles: %d\n", nb);
}

// Search Book

void searchBook(int type)
{
    char name[LEN];
    int i, found = 0;

    if (type == 1)
        textInput("Enter Book Name: ", name, LEN);
    else
        textInput("Enter Author Name: ", name, LEN);

    for (i = 0; i < nb; i++)
    {
        if ((type == 1 &&
             strstr(books[i].name, name) != NULL) ||
            (type == 2 &&
             strstr(books[i].author, name) != NULL))
        {
            showBook(i);
            found++;
        }
    }

    if (found == 0)
        printf("Book Not Found!\n");
}

// Select Book

int selectBook()
{
    char name[LEN], author[LEN];
    int index;

    textInput("Enter Book Name: ", name, LEN);
    textInput("Enter Author Name: ", author, LEN);

    index = findBook(name, author);

    if (index == -1)
        printf("Book Not Found!\n");

    return index;
}

// Member Management

void memberMenu()
{
    int choice, i, found;
    long long id;
    char search[LEN], idText[30];

    do
    {
        printf("\n===== MEMBER MANAGEMENT =====\n");

        printf("1. Add Student\n");
        printf("2. Add Teacher\n");
        printf("3. Display Student List\n");
        printf("4. Display Teacher List\n");
        printf("5. Search Member\n");
        printf("6. Update Member\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 1 || choice == 2)
        {
            id = number("Enter Member ID: ");

            if (id == 0 || findMember(id) != -1 ||
                nm == MAX)
            {
                printf("Invalid ID or List Full!\n");
                continue;
            }

            members[nm].id = id;
            members[nm].role = choice;

            textInput("Enter Name: ",
                      members[nm].name, LEN);

            textInput("Enter Phone: ",
                      members[nm].phone, 30);

            textInput("Enter Email: ",
                      members[nm].email, LEN);

            textInput("Enter Department: ",
                      members[nm].department, LEN);

            sprintf(members[nm].username, "%lld", id);

            strcpy(members[nm].password, "1234");

            printf("Username: %s\n", members[nm].username);
            printf("Password: 1234\n");

            nm++;

            saveMembers();

            printf("Member Added Successfully!\n");
        }

        else if (choice == 3 || choice == 4)
        {
            found = 0;

            for (i = 0; i < nm; i++)
            {
                if (members[i].role == choice - 2)
                {
                    showMember(i);
                    found++;
                }
            }

            printf("Total Members: %d\n", found);
        }

        else if (choice == 5)
        {
            textInput("Search ID, Name, Phone or Email: ",
                      search, LEN);

            found = 0;

            for (i = 0; i < nm; i++)
            {
                sprintf(idText, "%lld", members[i].id);

                if (strcmp(idText, search) == 0 ||
                    strstr(members[i].name, search) != NULL ||
                    strstr(members[i].phone, search) != NULL ||
                    strstr(members[i].email, search) != NULL)
                {
                    showMember(i);
                    found++;
                }
            }

            if (found == 0)
                printf("Member Not Found!\n");
        }

        else if (choice == 6)
        {
            id = number("Enter Member ID: ");

            i = findMember(id);

            if (i == -1)
            {
                printf("Member Not Found!\n");
                continue;
            }

            textInput("Enter New Name: ",
                      members[i].name, LEN);

            textInput("Enter New Phone: ",
                      members[i].phone, 30);

            textInput("Enter New Email: ",
                      members[i].email, LEN);

            textInput("Enter New Department: ",
                      members[i].department, LEN);

            saveMembers();

            printf("Member Updated Successfully!\n");
        }

    } while (choice != 0);
}

// Category-wise Book List

void categoryBooks(char name[], int type)
{
    int i, found = 0;

    for (i = 0; i < nb; i++)
    {
        if ((type == 1 &&
             strcmp(books[i].author, name) == 0) ||
            (type == 2 &&
             strcmp(books[i].rack, name) == 0) ||
            (type == 3 &&
             strcmp(books[i].genre, name) == 0))
        {
            showBook(i);
            found++;
        }
    }

    printf("Total Matching Books: %d\n", found);
}

// Author and Genre Management

void categoryMenu(struct Category list[],
                  int *count, char title[], int type)
{
    int choice, i, index;
    char name[LEN], newName[LEN];

    do
    {
        printf("\n===== %s MANAGEMENT =====\n", title);

        printf("1. Add New %s\n", title);
        printf("2. Display %s List\n", title);
        printf("3. Search %s\n", title);
        printf("4. %s-wise Book List\n", title);
        printf("5. Update %s\n", title);
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 1)
        {
            textInput("Enter Name: ", name, LEN);

            if (findCategory(list, *count, name) != -1 ||
                *count == MAX)
            {
                printf("Duplicate Name or List Full!\n");
                continue;
            }

            strcpy(list[*count].name, name);

            list[*count].capacity = 0;

            (*count)++;

            saveData();

            printf("Added Successfully!\n");
        }

        else if (choice == 2)
        {
            for (i = 0; i < *count; i++)
            {
                printf("%d. %s\n", i + 1, list[i].name);
            }
        }

        else if (choice == 3 || choice == 4)
        {
            textInput("Enter Name: ", name, LEN);

            index = findCategory(list, *count, name);

            if (index == -1)
                printf("Not Found!\n");
            else
            {
                printf("Name: %s\n", list[index].name);

                categoryBooks(name, type);
            }
        }

        else if (choice == 5)
        {
            textInput("Enter Existing Name: ", name, LEN);

            index = findCategory(list, *count, name);

            if (index == -1)
            {
                printf("Not Found!\n");
                continue;
            }

            textInput("Enter New Name: ", newName, LEN);

            if (findCategory(list, *count, newName) != -1)
            {
                printf("Name Already Exists!\n");
                continue;
            }

            strcpy(list[index].name, newName);

            for (i = 0; i < nb; i++)
            {
                if (type == 1 &&
                    strcmp(books[i].author, name) == 0)
                {
                    strcpy(books[i].author, newName);
                }

                if (type == 3 &&
                    strcmp(books[i].genre, name) == 0)
                {
                    strcpy(books[i].genre, newName);
                }
            }

            if (type == 1)
            {
                for (i = 0; i < nq; i++)
                {
                    if (strcmp(requests[i].author, name) == 0)
                    {
                        strcpy(requests[i].author, newName);
                    }
                }
            }

            saveData();

            printf("Updated Successfully!\n");
        }

    } while (choice != 0);
}

// Display Rack

void showRack(int i)
{
    int used = rackUsed(racks[i].name, -1);

    printf("\n------------------------------\n");

    printf("Rack Name : %s\n", racks[i].name);
    printf("Capacity  : %d\n", racks[i].capacity);
    printf("Used Space: %d\n", used);
    printf("Free Space: %d\n", racks[i].capacity - used);

    printf("------------------------------\n");
}

void displayRacks()
{
    int i;

    for (i = 0; i < nr; i++)
        showRack(i);
}

// Arrange Books Using Bubble Sort

void arrangeBooks(int type)
{
    int i, j;
    char name[LEN];
    struct Book temp;

    textInput("Enter Rack Name: ", name, LEN);

    if (findCategory(racks, nr, name) == -1)
    {
        printf("Rack Not Found!\n");
        return;
    }

    for (i = 0; i < nb - 1; i++)
    {
        for (j = 0; j < nb - i - 1; j++)
        {
            if ((type == 1 &&
                 strcmp(books[j].name,
                        books[j + 1].name) > 0) ||
                (type == 2 &&
                 strcmp(books[j].author,
                        books[j + 1].author) > 0))
            {
                temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }

    printf("\n===== ARRANGED BOOK LIST =====\n");

    categoryBooks(name, 2);

    saveBooks();
}

// Rack Management

void rackMenu()
{
    int choice, index, capacity;
    char name[LEN];

    do
    {
        printf("\n===== RACK MANAGEMENT =====\n");

        printf("1. Add Rack\n");
        printf("2. Display Rack List\n");
        printf("3. Rack-wise Book List\n");
        printf("4. Search Rack by Book Name\n");
        printf("5. Search Rack by Author Name\n");
        printf("6. Arrange by Book Name\n");
        printf("7. Arrange by Author Name\n");
        printf("8. Update Rack Capacity\n");
        printf("9. Search Rack\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        switch (choice)
        {
            case 1:

                textInput("Enter Rack Name: ", name, LEN);

                if (findCategory(racks, nr, name) != -1 ||
                    nr == MAX)
                {
                    printf("Duplicate Rack or List Full!\n");
                    break;
                }

                capacity = smallNumber("Enter Capacity: ");

                if (capacity == 0)
                {
                    printf("Invalid Capacity!\n");
                    break;
                }

                strcpy(racks[nr].name, name);

                racks[nr].capacity = capacity;

                nr++;

                saveCategories("racks.txt", racks, nr);

                printf("Rack Added Successfully!\n");

                break;

            case 2:

                displayRacks();

                break;

            case 3:

                textInput("Enter Rack Name: ", name, LEN);

                categoryBooks(name, 2);

                break;

            case 4:

                searchBook(1);

                break;

            case 5:

                searchBook(2);

                break;

            case 6:

                arrangeBooks(1);

                break;

            case 7:

                arrangeBooks(2);

                break;

            case 8:

                textInput("Enter Rack Name: ", name, LEN);

                index = findCategory(racks, nr, name);

                if (index == -1)
                {
                    printf("Rack Not Found!\n");
                    break;
                }

                capacity = smallNumber("Enter New Capacity: ");

                if (capacity == 0 ||
                    capacity < rackUsed(name, -1))
                {
                    printf("Not Enough Rack Space!\n");
                    break;
                }

                racks[index].capacity = capacity;

                saveCategories("racks.txt", racks, nr);

                printf("Capacity Updated!\n");

                break;

            case 9:

                textInput("Enter Rack Name: ", name, LEN);

                index = findCategory(racks, nr, name);

                if (index == -1)
                    printf("Rack Not Found!\n");
                else
                    showRack(index);

                break;
        }

    } while (choice != 0);
}

// Book Details Input

int bookDetails(struct Book *b, int oldIndex)
{
    int rackIndex, duplicate;

    textInput("Enter Book Name: ", b->name, LEN);
    textInput("Enter Author Name: ", b->author, LEN);
    textInput("Enter Genre: ", b->genre, LEN);
    textInput("Enter Rack Name: ", b->rack, LEN);
    textInput("Enter Shelf: ", b->shelf, LEN);

    b->copies = smallNumber("Enter Total Copies: ");

    if (findCategory(authors, na, b->author) == -1)
    {
        printf("Author Not Found!\n");
        return 0;
    }

    if (findCategory(genres, ng, b->genre) == -1)
    {
        printf("Genre Not Found!\n");
        return 0;
    }

    rackIndex = findCategory(racks, nr, b->rack);

    if (rackIndex == -1)
    {
        printf("Rack Not Found!\n");
        return 0;
    }

    duplicate = findBook(b->name, b->author);

    if (duplicate != -1 && duplicate != oldIndex)
    {
        printf("Book Already Exists!\n");
        return 0;
    }

    if (b->copies < 1)
    {
        printf("Invalid Number of Copies!\n");
        return 0;
    }

    if (b->copies >
        racks[rackIndex].capacity -
        rackUsed(b->rack, oldIndex))
    {
        printf("Not Enough Rack Space!\n");
        return 0;
    }

    return 1;
}

// Book Management

void bookMenu()
{
    int choice, index, i, linked;
    struct Book b;

    do
    {
        printf("\n===== BOOK MANAGEMENT =====\n");

        printf("1. Add Book\n");
        printf("2. Display Book List\n");
        printf("3. Search by Book Name\n");
        printf("4. Search by Author Name\n");
        printf("5. Update Book\n");
        printf("6. Delete Book\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 1)
        {
            if (nb == MAX)
            {
                printf("Book List Full!\n");
                continue;
            }

            if (bookDetails(&b, -1))
            {
                books[nb] = b;

                nb++;

                saveBooks();

                printf("Book Added Successfully!\n");
            }
        }

        else if (choice == 2)
            displayBooks();

        else if (choice == 3)
            searchBook(1);

        else if (choice == 4)
            searchBook(2);

        else if (choice == 5)
        {
            index = selectBook();

            if (index == -1)
                continue;

            if (bookDetails(&b, index))
            {
                if (b.copies <
                    books[index].copies -
                    availableCopies(index))
                {
                    printf("Cannot Reduce Book Copies!\n");
                    continue;
                }

                for (i = 0; i < nq; i++)
                {
                    if (strcmp(requests[i].book,
                               books[index].name) == 0 &&
                        strcmp(requests[i].author,
                               books[index].author) == 0)
                    {
                        strcpy(requests[i].book, b.name);
                        strcpy(requests[i].author, b.author);
                    }
                }

                books[index] = b;

                saveData();

                printf("Book Updated Successfully!\n");
            }
        }

        else if (choice == 6)
        {
            index = selectBook();

            if (index == -1)
                continue;

            linked = 0;

            for (i = 0; i < nq; i++)
            {
                if (strcmp(requests[i].book,
                           books[index].name) == 0 &&
                    strcmp(requests[i].author,
                           books[index].author) == 0)
                {
                    linked = 1;
                }
            }

            if (linked == 1)
            {
                printf("Book Has Request History!\n");
                continue;
            }

            for (i = index; i < nb - 1; i++)
                books[i] = books[i + 1];

            nb--;

            saveBooks();

            printf("Book Deleted Successfully!\n");
        }

    } while (choice != 0);
}

// Display Library Card

void showCard(int index)
{
    int m;

    if (index == -1)
    {
        printf("Library Card Not Generated!\n");
        return;
    }

    m = findMember(cards[index].memberId);

    if (m == -1)
        return;

    printf("\n================================\n");
    printf("       CODEBLOOM LIBRARY\n");
    printf("          LIBRARY CARD\n");
    printf("================================\n");

    printf("Card Number: %s\n", cards[index].cardNumber);
    printf("Member ID  : %lld\n", members[m].id);
    printf("Name       : %s\n", members[m].name);
    printf("Department : %s\n", members[m].department);

    if (members[m].role == 1)
        printf("Member Type: Student\n");
    else
        printf("Member Type: Teacher\n");

    printf("Issue Date : ");

    showDate(cards[index].issueDate);

    printf("\n");

    if (cards[index].active == 1)
        printf("Status     : ACTIVE\n");
    else
        printf("Status     : INACTIVE\n");

    printf("================================\n");
}

// Library Card Management

void cardMenu()
{
    int choice, i, m, found;
    long long id;
    char search[LEN], idText[30];

    do
    {
        printf("\n===== LIBRARY CARD MANAGEMENT =====\n");

        printf("1. Generate Student Card\n");
        printf("2. Generate Teacher Card\n");
        printf("3. Display All Library Cards\n");
        printf("4. Search Library Card\n");
        printf("5. Reactivate Library Card\n");
        printf("6. Deactivate Library Card\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 1 || choice == 2)
        {
            id = number("Enter Member ID: ");

            m = findMember(id);

            if (m == -1 || members[m].role != choice)
            {
                printf("Invalid Member!\n");
                continue;
            }

            if (findCard(id) != -1 || nc == MAX)
            {
                printf("Card Already Exists or List Full!\n");
                continue;
            }

            cards[nc].memberId = id;

            sprintf(cards[nc].cardNumber, "LC%lld", id);

            cards[nc].active = 1;
            cards[nc].issueDate = time(NULL);

            nc++;

            saveCards();

            printf("Library Card Generated!\n");

            showCard(nc - 1);
        }

        else if (choice == 3)
        {
            for (i = 0; i < nc; i++)
                showCard(i);
        }

        else if (choice == 4)
        {
            textInput("Search Card Number, ID or Name: ",
                      search, LEN);

            found = 0;

            for (i = 0; i < nc; i++)
            {
                m = findMember(cards[i].memberId);

                if (m == -1)
                    continue;

                sprintf(idText, "%lld", cards[i].memberId);

                if (strcmp(cards[i].cardNumber, search) == 0 ||
                    strcmp(idText, search) == 0 ||
                    strstr(members[m].name, search) != NULL)
                {
                    showCard(i);
                    found++;
                }
            }

            if (found == 0)
                printf("Library Card Not Found!\n");
        }

        else if (choice == 5 || choice == 6)
        {
            id = number("Enter Member ID: ");

            i = findCard(id);

            if (i == -1)
            {
                printf("Library Card Not Found!\n");
                continue;
            }

            if (choice == 5)
                cards[i].active = 1;
            else
                cards[i].active = 0;

            saveCards();

            showCard(i);
        }

    } while (choice != 0);
}

// Display Borrowing Request

void showRequest(int i)
{
    int m = findMember(requests[i].memberId);

    printf("\n------------------------------\n");

    printf("Request ID : %d\n", requests[i].id);
    printf("Member ID  : %lld\n", requests[i].memberId);

    if (m != -1)
        printf("Member Name: %s\n", members[m].name);

    printf("Book Name  : %s\n", requests[i].book);
    printf("Author Name: %s\n", requests[i].author);

    printf("Status     : %s\n",
           statusName[requests[i].status]);

    if (requests[i].status == 0)
        printf("Waiting for Admin Approval.\n");

    if (requests[i].status == 4 ||
        requests[i].status == 5)
    {
        printf("Due Date   : ");

        showDate(requests[i].dueDate);

        printf("\n");
    }

    if (requests[i].status == 5)
    {
        printf("Returned On: ");

        showDate(requests[i].returnDate);

        printf("\n");
    }

    printf("------------------------------\n");
}

// Display Requests by Status

void displayRequests(long long memberId, int status)
{
    int i, found = 0;

    for (i = 0; i < nq; i++)
    {
        if ((memberId == 0 ||
             requests[i].memberId == memberId) &&
            (status == -1 ||
             requests[i].status == status))
        {
            showRequest(i);
            found++;
        }
    }

    printf("Total Records: %d\n", found);
}

// Search Request

void searchRequest(int status)
{
    int i, found = 0;
    char search[LEN], idText[30];

    textInput("Search Request ID or Book Name: ",
              search, LEN);

    for (i = 0; i < nq; i++)
    {
        sprintf(idText, "%d", requests[i].id);

        if ((status == -1 ||
             requests[i].status == status) &&
            (strcmp(idText, search) == 0 ||
             strstr(requests[i].book, search) != NULL))
        {
            showRequest(i);
            found++;
        }
    }

    if (found == 0)
        printf("Request Not Found!\n");
}

// Admin Borrowing Request Management

void requestMenu()
{
    int choice, id, index, b;

    do
    {
        printf("\n===== BORROWING REQUEST MANAGEMENT =====\n");

        printf("1. Display All Requests\n");
        printf("2. Display Pending Requests\n");
        printf("3. Display Approved Requests\n");
        printf("4. Display Rejected Requests\n");
        printf("5. Search Request\n");
        printf("6. Approve Request\n");
        printf("7. Reject Request\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 1)
            displayRequests(0, -1);

        else if (choice == 2)
            displayRequests(0, 0);

        else if (choice == 3)
            displayRequests(0, 1);

        else if (choice == 4)
            displayRequests(0, 2);

        else if (choice == 5)
            searchRequest(-1);

        else if (choice == 6 || choice == 7)
        {
            id = smallNumber("Enter Request ID: ");

            index = findRequest(id);

            if (index == -1 ||
                requests[index].status != 0)
            {
                printf("Pending Request Not Found!\n");
                continue;
            }

            if (choice == 6)
            {
                b = findBook(requests[index].book,
                             requests[index].author);

                if (b == -1 ||
                    availableCopies(b) < 1 ||
                    !activeCard(requests[index].memberId))
                {
                    printf("Cannot Approve Request!\n");
                    continue;
                }

                requests[index].status = 1;

                printf("Request Approved!\n");
            }
            else
            {
                requests[index].status = 2;

                printf("Request Rejected!\n");
            }

            saveRequests();

            showRequest(index);
        }

    } while (choice != 0);
}

// Student and Teacher Borrowing Request

void borrowingMenu(long long memberId)
{
    int choice, index, i, id, duplicate;

    do
    {
        printf("\n===== BORROWING REQUEST =====\n");

        printf("1. Search Book Availability\n");
        printf("2. Create Borrowing Request\n");
        printf("3. View My Request Status\n");
        printf("4. Cancel Pending Request\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 1)
            searchBook(1);

        else if (choice == 2)
        {
            if (!activeCard(memberId))
            {
                printf("Active Library Card Required!\n");
                continue;
            }

            if (nq == MAX)
            {
                printf("Request List Full!\n");
                continue;
            }

            index = selectBook();

            if (index == -1)
                continue;

            if (availableCopies(index) < 1)
            {
                printf("Book Not Available!\n");
                continue;
            }

            duplicate = 0;

            for (i = 0; i < nq; i++)
            {
                if (requests[i].memberId == memberId &&
                    strcmp(requests[i].book,
                           books[index].name) == 0 &&
                    strcmp(requests[i].author,
                           books[index].author) == 0 &&
                    (requests[i].status == 0 ||
                     requests[i].status == 1 ||
                     requests[i].status == 4))
                {
                    duplicate = 1;
                }
            }

            if (duplicate == 1)
            {
                printf("Request Already Exists!\n");
                continue;
            }

            if (nq == 0)
                requests[nq].id = 501;
            else
                requests[nq].id = requests[nq - 1].id + 1;

            requests[nq].memberId = memberId;

            strcpy(requests[nq].book, books[index].name);
            strcpy(requests[nq].author, books[index].author);

            requests[nq].status = 0;
            requests[nq].dueDate = 0;
            requests[nq].returnDate = 0;

            nq++;

            saveRequests();

            printf("Request Created Successfully!\n");

            showRequest(nq - 1);
        }

        else if (choice == 3)
        {
            displayRequests(memberId, -1);
        }

        else if (choice == 4)
        {
            id = smallNumber("Enter Request ID: ");

            index = findRequest(id);

            if (index == -1 ||
                requests[index].memberId != memberId ||
                requests[index].status != 0)
            {
                printf("Pending Request Not Found!\n");
                continue;
            }

            requests[index].status = 3;

            saveRequests();

            printf("Request Cancelled Successfully!\n");
        }

    } while (choice != 0);
}

// Book Lending

void lendingMenu()
{
    int choice, id, index, days;

    do
    {
        printf("\n===== BOOK LENDING =====\n");

        printf("1. Display Approved Requests\n");
        printf("2. Issue Book\n");
        printf("3. Display Borrowed Books\n");
        printf("4. Search Borrowed Book\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 1)
            displayRequests(0, 1);

        else if (choice == 2)
        {
            id = smallNumber("Enter Approved Request ID: ");

            index = findRequest(id);

            if (index == -1 ||
                requests[index].status != 1)
            {
                printf("Approved Request Not Found!\n");
                continue;
            }

            if (!activeCard(requests[index].memberId))
            {
                printf("Active Library Card Required!\n");
                continue;
            }

            days = smallNumber("Enter Borrowing Days: ");

            if (days < 1 || days > 365)
            {
                printf("Invalid Borrowing Days!\n");
                continue;
            }

            requests[index].status = 4;

            requests[index].dueDate =
                (long long)time(NULL) + days * 86400LL;

            saveRequests();
            saveLending();

            printf("Book Issued Successfully!\n");

            showRequest(index);
        }

        else if (choice == 3)
            displayRequests(0, 4);

        else if (choice == 4)
            searchRequest(4);

    } while (choice != 0);
}

// Book Receive

void receiveMenu()
{
    int choice, id, index;

    do
    {
        printf("\n===== BOOK RECEIVE =====\n");

        printf("1. Receive Returned Book\n");
        printf("2. Display Returned Books\n");
        printf("3. Search Return History\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 1)
        {
            id = smallNumber("Enter Request ID: ");

            index = findRequest(id);

            if (index == -1 ||
                requests[index].status != 4)
            {
                printf("Borrowed Book Not Found!\n");
                continue;
            }

            requests[index].status = 5;

            requests[index].returnDate = time(NULL);

            saveRequests();
            saveLending();
            saveReturns();

            printf("Book Returned Successfully!\n");

            showRequest(index);
        }

        else if (choice == 2)
            displayRequests(0, 5);

        else if (choice == 3)
            searchRequest(5);

    } while (choice != 0);
}

// Return Date Status

int returnStatus(long long dueDate)
{
    time_t now = time(NULL);
    struct tm today = *localtime(&now);

    time_t start, tomorrow;

    today.tm_hour = 0;
    today.tm_min = 0;
    today.tm_sec = 0;

    start = mktime(&today);

    today.tm_mday++;

    tomorrow = mktime(&today);

    if (dueDate < start)
        return 3;

    if (dueDate < tomorrow)
        return 2;

    return 1;
}

// Smart Return Alert

void returnAlert(long long memberId)
{
    int choice, i, found;
    long long id;

    do
    {
        printf("\n===== SMART RETURN ALERT =====\n");

        printf("1. Upcoming Returns\n");
        printf("2. Today's Returns\n");
        printf("3. Overdue Books\n");

        if (memberId == 0)
            printf("4. Search Member Return Status\n");

        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 0)
            break;

        if (choice > 4 ||
            (choice == 4 && memberId != 0))
        {
            printf("Invalid Choice!\n");
            continue;
        }

        id = memberId;

        if (choice == 4)
        {
            id = number("Enter Member ID: ");

            if (findMember(id) == -1)
            {
                printf("Member Not Found!\n");
                continue;
            }
        }

        found = 0;

        for (i = 0; i < nq; i++)
        {
            if (requests[i].status == 4 &&
                (id == 0 || requests[i].memberId == id))
            {
                if (choice == 4 ||
                    returnStatus(requests[i].dueDate) == choice)
                {
                    showRequest(i);

                    if (returnStatus(requests[i].dueDate) == 3)
                        printf("Alert: OVERDUE!\n");

                    else if (returnStatus(requests[i].dueDate) == 2)
                        printf("Alert: RETURN TODAY!\n");

                    else
                        printf("Alert: UPCOMING RETURN!\n");

                    found++;
                }
            }
        }

        printf("Total Records: %d\n", found);

    } while (choice != 0);
}

// Analytics Dashboard

void analyticsMenu()
{
    int choice, i, j;
    int students, teachers, total;
    int available, borrowed, pending;
    int count, highest;

    do
    {
        printf("\n===== ANALYTICS DASHBOARD =====\n");

        printf("1. Total Students and Teachers\n");
        printf("2. Total Books and Authors\n");
        printf("3. Available and Borrowed Books\n");
        printf("4. Pending Borrowing Requests\n");
        printf("5. Most Borrowed Books\n");
        printf("6. Rack Capacity Report\n");
        printf("7. Overdue Book Report\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        students = 0;
        teachers = 0;
        total = 0;
        available = 0;
        borrowed = 0;
        pending = 0;

        for (i = 0; i < nm; i++)
        {
            if (members[i].role == 1)
                students++;
            else
                teachers++;
        }

        for (i = 0; i < nb; i++)
        {
            total += books[i].copies;

            available += availableCopies(i);
        }

        for (i = 0; i < nq; i++)
        {
            if (requests[i].status == 0)
                pending++;

            if (requests[i].status == 4)
                borrowed++;
        }

        if (choice == 1)
        {
            printf("Total Students: %d\n", students);
            printf("Total Teachers: %d\n", teachers);
            printf("Total Members : %d\n", nm);
        }

        else if (choice == 2)
        {
            printf("Total Book Titles: %d\n", nb);
            printf("Total Book Copies: %d\n", total);
            printf("Total Authors    : %d\n", na);
            printf("Total Genres     : %d\n", ng);
        }

        else if (choice == 3)
        {
            printf("Available Copies: %d\n", available);
            printf("Borrowed Copies : %d\n", borrowed);

            printf("Reserved Copies : %d\n",
                   total - available - borrowed);
        }

        else if (choice == 4)
        {
            printf("Pending Requests: %d\n", pending);

            displayRequests(0, 0);
        }

        else if (choice == 5)
        {
            highest = 0;

            for (i = 0; i < nb; i++)
            {
                count = 0;

                for (j = 0; j < nq; j++)
                {
                    if (strcmp(books[i].name,
                               requests[j].book) == 0 &&
                        strcmp(books[i].author,
                               requests[j].author) == 0 &&
                        (requests[j].status == 4 ||
                         requests[j].status == 5))
                    {
                        count++;
                    }
                }

                if (count > highest)
                    highest = count;
            }

            for (i = 0; i < nb; i++)
            {
                count = 0;

                for (j = 0; j < nq; j++)
                {
                    if (strcmp(books[i].name,
                               requests[j].book) == 0 &&
                        strcmp(books[i].author,
                               requests[j].author) == 0 &&
                        (requests[j].status == 4 ||
                         requests[j].status == 5))
                    {
                        count++;
                    }
                }

                if (count == highest && highest > 0)
                {
                    printf("\nBook Name: %s\n", books[i].name);
                    printf("Author   : %s\n", books[i].author);
                    printf("Times Borrowed: %d\n", count);
                }
            }

            if (highest == 0)
                printf("No Borrowing History!\n");
        }

        else if (choice == 6)
            displayRacks();

        else if (choice == 7)
        {
            count = 0;

            for (i = 0; i < nq; i++)
            {
                if (requests[i].status == 4 &&
                    returnStatus(requests[i].dueDate) == 3)
                {
                    showRequest(i);
                    count++;
                }
            }

            printf("Total Overdue Books: %d\n", count);
        }

    } while (choice != 0);
}

// My Profile

void profileMenu(int index)
{
    int choice;
    char password[LEN];

    do
    {
        printf("\n===== MY PROFILE =====\n");

        printf("1. View Profile\n");
        printf("2. Change Password\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 1)
            showMember(index);

        else if (choice == 2)
        {
            textInput("Enter Current Password: ",
                      password, LEN);

            if (strcmp(password,
                       members[index].password) != 0)
            {
                printf("Incorrect Password!\n");
                continue;
            }

            textInput("Enter New Password: ",
                      members[index].password, LEN);

            saveMembers();

            printf("Password Changed Successfully!\n");
        }

    } while (choice != 0);
}

// My Library Card

void myCard(long long memberId)
{
    int choice, index;

    do
    {
        printf("\n===== MY LIBRARY CARD =====\n");

        printf("1. View My Library Card\n");
        printf("2. Check Card Status\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        index = findCard(memberId);

        if (choice == 1)
            showCard(index);

        else if (choice == 2)
        {
            if (index == -1)
                printf("Library Card Not Generated!\n");

            else if (cards[index].active == 1)
                printf("Card Status: ACTIVE\n");

            else
                printf("Card Status: INACTIVE\n");
        }

    } while (choice != 0);
}

// Student and Teacher Book Search

void readerBookMenu()
{
    int choice, index;

    do
    {
        printf("\n===== SEARCH BOOK =====\n");

        printf("1. Search by Book Name\n");
        printf("2. Search by Author Name\n");
        printf("3. Check Book Availability\n");
        printf("4. Display All Books\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 1)
            searchBook(1);

        else if (choice == 2)
            searchBook(2);

        else if (choice == 3)
        {
            index = selectBook();

            if (index != -1)
                showBook(index);
        }

        else if (choice == 4)
            displayBooks();

    } while (choice != 0);
}

// Rack Information

void rackInformation()
{
    int choice;
    char name[LEN];

    do
    {
        printf("\n===== RACK INFORMATION =====\n");

        printf("1. Search Rack by Book Name\n");
        printf("2. Search Rack by Author Name\n");
        printf("3. Rack-wise Book List\n");
        printf("4. Display Rack List\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 1)
            searchBook(1);

        else if (choice == 2)
            searchBook(2);

        else if (choice == 3)
        {
            textInput("Enter Rack Name: ", name, LEN);

            categoryBooks(name, 2);
        }

        else if (choice == 4)
            displayRacks();

    } while (choice != 0);
}

// Genre Information

void genreInformation()
{
    int choice, i;
    char name[LEN];

    do
    {
        printf("\n===== GENRE INFORMATION =====\n");

        printf("1. Display Genre List\n");
        printf("2. Search Genre\n");
        printf("3. Genre-wise Book List\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 1)
        {
            for (i = 0; i < ng; i++)
                printf("%d. %s\n", i + 1, genres[i].name);
        }

        else if (choice == 2 || choice == 3)
        {
            textInput("Enter Genre Name: ", name, LEN);

            i = findCategory(genres, ng, name);

            if (i == -1)
                printf("Genre Not Found!\n");
            else
                categoryBooks(name, 3);
        }

    } while (choice != 0);
}

// My Borrowed Books

void myBorrowedBooks(long long memberId)
{
    int choice, i;

    do
    {
        printf("\n===== MY BORROWED BOOKS =====\n");

        printf("1. Currently Borrowed Books\n");
        printf("2. Return History\n");
        printf("3. Check Return Date\n");
        printf("0. Back\n");

        choice = smallNumber("Enter Choice: ");

        if (choice == 1)
            displayRequests(memberId, 4);

        else if (choice == 2)
            displayRequests(memberId, 5);

        else if (choice == 3)
        {
            for (i = 0; i < nq; i++)
            {
                if (requests[i].memberId == memberId &&
                    requests[i].status == 4)
                {
                    printf("\nBook Name: %s\n",
                           requests[i].book);

                    printf("Return Date: ");

                    showDate(requests[i].dueDate);

                    printf("\n");
                }
            }
        }

    } while (choice != 0);
}

// Admin Dashboard

void adminDashboard()
{
    int choice;

    do
    {
        printf("\n===== ADMIN DASHBOARD =====\n");

        printf("1. Member Management\n");
        printf("2. Author Management\n");
        printf("3. Rack Management\n");
        printf("4. Genre Management\n");
        printf("5. Book Management\n");
        printf("6. Borrowing Request Management\n");
        printf("7. Library Card Management\n");
        printf("8. Book Lending\n");
        printf("9. Book Receive\n");
        printf("10. Smart Return Alert\n");
        printf("11. Analytics Dashboard\n");
        printf("0. Logout\n");

        choice = smallNumber("Enter Choice: ");

        switch (choice)
        {
            case 1:

                memberMenu();
                break;

            case 2:

                categoryMenu(authors, &na, "Author", 1);
                break;

            case 3:

                rackMenu();
                break;

            case 4:

                categoryMenu(genres, &ng, "Genre", 3);
                break;

            case 5:

                bookMenu();
                break;

            case 6:

                requestMenu();
                break;

            case 7:

                cardMenu();
                break;

            case 8:

                lendingMenu();
                break;

            case 9:

                receiveMenu();
                break;

            case 10:

                returnAlert(0);
                break;

            case 11:

                analyticsMenu();
                break;

            case 0:

                printf("Admin Logged Out!\n");
                break;

            default:

                printf("Invalid Choice!\n");
        }

    } while (choice != 0);
}

// Student and Teacher Dashboard

void readerDashboard(int index)
{
    int choice;

    long long memberId = members[index].id;

    do
    {
        if (members[index].role == 1)
            printf("\n===== STUDENT DASHBOARD =====\n");
        else
            printf("\n===== TEACHER DASHBOARD =====\n");

        printf("Welcome, %s\n", members[index].name);

        printf("1. My Profile\n");
        printf("2. My Library Card\n");
        printf("3. Search Book\n");
        printf("4. Rack Information\n");
        printf("5. Genre-wise Books\n");
        printf("6. Borrowing Request\n");
        printf("7. My Borrowed Books\n");
        printf("8. Smart Return Alert\n");
        printf("0. Logout\n");

        choice = smallNumber("Enter Choice: ");

        switch (choice)
        {
            case 1:

                profileMenu(index);
                break;

            case 2:

                myCard(memberId);
                break;

            case 3:

                readerBookMenu();
                break;

            case 4:

                rackInformation();
                break;

            case 5:

                genreInformation();
                break;

            case 6:

                borrowingMenu(memberId);
                break;

            case 7:

                myBorrowedBooks(memberId);
                break;

            case 8:

                returnAlert(memberId);
                break;

            case 0:

                printf("Logged Out Successfully!\n");
                break;

            default:

                printf("Invalid Choice!\n");
        }

    } while (choice != 0);
}

// Admin Login

void adminLogin()
{
    char username[LEN], password[LEN];

    printf("\n===== ADMIN LOGIN =====\n");

    textInput("Username: ", username, LEN);
    textInput("Password: ", password, LEN);

    if (strcmp(username, "admin") == 0 &&
        strcmp(password, "1234") == 0)
    {
        printf("Login Successful!\n");

        adminDashboard();
    }
    else
    {
        printf("Invalid Username or Password!\n");
    }
}

// Student and Teacher Login

void memberLogin(int role)
{
    char username[LEN], password[LEN];
    int i;

    if (role == 1)
        printf("\n===== STUDENT LOGIN =====\n");
    else
        printf("\n===== TEACHER LOGIN =====\n");

    textInput("Username: ", username, LEN);
    textInput("Password: ", password, LEN);

    for (i = 0; i < nm; i++)
    {
        if (members[i].role == role &&
            strcmp(members[i].username, username) == 0 &&
            strcmp(members[i].password, password) == 0)
        {
            printf("Login Successful!\n");

            readerDashboard(i);

            return;
        }
    }

    printf("Invalid Username or Password!\n");
}

// Main Function

int main()
{
    int choice;
    FILE *fp;

    fp = fopen("members.txt", "r");

    if (fp == NULL)
    {
        demoData();
    }
    else
    {
        fclose(fp);

        loadData();
    }

    do
    {
        printf("\n====================================\n");
        printf("      LIBRARY MANAGEMENT SYSTEM\n");
        printf("           Team: CodeBloom\n");
        printf("====================================\n");

        printf("1. Admin Login\n");
        printf("2. Teacher Login\n");
        printf("3. Student Login\n");
        printf("0. Exit\n");

        choice = smallNumber("Enter Choice: ");

        switch (choice)
        {
            case 1:

                adminLogin();
                break;

            case 2:

                memberLogin(2);
                break;

            case 3:

                memberLogin(1);
                break;

            case 0:

                printf("Thank You for Using CodeBloom Library!\n");
                break;

            default:

                printf("Invalid Choice!\n");
        }

    } while (choice != 0);

    return 0;
}
