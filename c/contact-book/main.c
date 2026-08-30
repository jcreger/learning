#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#if defined(__linux__) || defined(__unix__) || defined(__APPLE__)
#include <strings.h>
#endif

#define PROMPT_SIZE 256
#define STD_DELAY 1000

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float f32;
typedef double f64;

typedef struct {
    char name[32];
    char phone[16];
    u16 age;
} Contact;

// Clear console support for both Windows and Linux */
void clear() {
#if defined(__linux__) || defined(__unix__) || defined(__APPLE__)
    system("clear");
#endif
#if defined(_WIN32) || defined(__WIN64)
    system("cls");
#endif
}

// Case insensitive sorting for Windows/Linux
i32 stringCompare(char str1[], char str2[]) {
#if defined(__linux__) || defined(__unix__) || defined(__APPLE__)
    i32 result = strcasecmp(str1, str2);
    return result;
#endif
#if defined(_WIN32) || defined(_WIN64)
    i32 result = _stricmp(str1, str2);
    return result;
#endif
}

// Inefficient sleep function without <Windows.h> dependency
void delay(u16 milliseconds) {
    i32 startTime = clock() * 1000 / CLOCKS_PER_SEC;
    while (clock() * 1000 / CLOCKS_PER_SEC < startTime + milliseconds)
        ;
}

// Invalid input message
void invalidInput() {
    clear();
    printf("Invalid input");
    delay(STD_DELAY);
    clear();
}

// Menu loop with scanf() bound check and cleanup
i32 menuInput(u8 menuSize, char menuText[PROMPT_SIZE]) {
    i32 userNav;
    while (true) {
        printf("%s", menuText);
        i32 result = scanf("%d", &userNav);
        while (getchar() != '\n')
            ;
        if (result != 0 && userNav <= menuSize && userNav > 0) {
            return userNav;
        }
        invalidInput();
        return -1;
    }
}

// Unsigned scanf() and cleanup
u16 scanInput(char inputText[PROMPT_SIZE]) {
    u16 userInput;
    while (true) {
        clear();
        printf("%s", inputText);
        u8 result = scanf("%hu", &userInput);
        while (getchar() != '\n')
            ;
        if (result != 0 && userInput <= 999 && userInput > 0) {
            return userInput;
        }
        invalidInput();
    }
}

// fgets() and string cleanup
void getStringInput(char inputText[], char destination[], u32 destSize) {
    printf("%s", inputText);
    ;
    fgets(destination, destSize, stdin);
    destination[strcspn(destination, "\n")] = '\0';
}

// Contact search and index retrieval
i32 searchName(Contact contactList[], i32 contactSize, char searchQuery[]) {
    i32 searchLen = strlen(searchQuery);
    for (i32 i = 0; i < contactSize; i++) {
        char *name = contactList[i].name;
        i32 nameLen = strlen(name);
        for (i32 j = 0; j <= nameLen - searchLen; j++) {
            bool matched = true;
            for (i32 k = 0; k < searchLen; k++) {
                if (name[j + k] != searchQuery[k]) {
                    matched = false;
                    break;
                }
            }
            if (matched) {
                return i;
            }
        }
    }
    return -1;
}

// Console pause until user inputs
void waitForInput() {
    char input;
    printf("\n\nPress enter to continue...");
    scanf("%c", &input);
}

// Swap structs
void swapArr(Contact *a, Contact *b) {
    Contact temp = *a;
    *a = *b;
    *b = temp;
}

// Sort structs A - Z
void sortArr(Contact arr[], u32 arrSize) {
    i32 arrS = arrSize;
    if (arrSize < 2) {
        return;
    }
    for (i32 i = 0; i < arrS - 1; i++) {
        bool swapped = false;
        for (i32 j = 0; j < arrS - 1 - i; j++) {
            if (stringCompare(arr[j].name, arr[j + 1].name) > 0) {
                swapArr(&arr[j], &arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

// Contact Delete
void contactDelete(Contact *contactList, i32 *contactSize) {
    char searchPrompt[PROMPT_SIZE];
    char searchQuery[32];
    u32 searchSize = sizeof(searchQuery) / sizeof(searchQuery[0]);
    sprintf(searchPrompt, "\n\nDelete: ");
    getStringInput(searchPrompt, searchQuery, searchSize);
    i32 searchResult = searchName(contactList, *contactSize, searchQuery);
    if (searchResult != -1) {
        for (i32 i = searchResult; i < *contactSize - 1; i++) {
            contactList[i] = contactList[i + 1];
        }
        (*contactSize)--;
        memset(&contactList[*contactSize], 0, sizeof(Contact));
        clear();
    } else {
        clear();
        printf("No match found");
        delay(STD_DELAY);
        clear();
    }
}

// Contact View
void contactView(Contact contactList[], i32 *contactSize) {
    bool active = true;

    clear();
    if (*contactSize > 0) {
        while (active) {
            sortArr(contactList, *contactSize);
            for (u8 i = 0; i < *contactSize; i++) {
                printf("%d | Name: %s | Phone Number: %s | Age: %u\n", i + 1,
                       contactList[i].name, contactList[i].phone,
                       contactList[i].age);
            }
            char menuText[PROMPT_SIZE];
            u8 menuSize = 2;
            sprintf(menuText, "\n\n1 | Delete Contact   2 | Quit\n");
            i32 userInput = menuInput(menuSize, menuText);
            if (userInput == -1) {
                continue;
            }
            switch (userInput) {
                case 1:
                    contactDelete(contactList, contactSize);
                    if (*contactSize == 0) {
                        active = false;
                    }
                    break;
                case 2:
                    active = false;
                    break;
            }
        }
    } else {
        printf("No contacts");
        delay(STD_DELAY);
    }
}

// Add Contact
void addContact(Contact contactList[], i32 *contactSize) {
    char name[32];
    char phone[16];
    char inputText[PROMPT_SIZE];
    ;
    sprintf(inputText, "Enter name: ");
    clear();
    getStringInput(inputText, name, 32);
    clear();
    sprintf(inputText, "Enter phone number: ");
    clear();
    getStringInput(inputText, phone, 16);
    sprintf(inputText, "Enter age: ");
    i16 age = scanInput(inputText);
    strcpy(contactList[*contactSize].name, name);
    strcpy(contactList[*contactSize].phone, phone);
    contactList[*contactSize].age = age;
    (*contactSize)++;
    clear();
    printf("Contact added");
    delay(STD_DELAY);
}

int main() {
    Contact contactList[20];
    i32 contactSize = 0;
    while (true) {
        clear();
        char menuText[PROMPT_SIZE];
        u8 menuSize = 5;
        sprintf(menuText,
                "%d/20 Contacts\n\nPlease select an option below:\n\n1|Add "
                "a "
                "Contact\n2|View All "
                "Contacts\n3|Search for a Contact by Name\n4|Check Age "
                "Statistics\n5|Quit\n\n> ",
                contactSize);
        i32 userNav = menuInput(menuSize, menuText);
        if (userNav == -1) {
            continue;
        };

        switch (userNav) {

            // Add contact
            case 1:
                if (contactSize < 20) {
                    addContact(contactList, &contactSize);
                } else {
                    clear();
                    printf("Contact list full");
                    delay(STD_DELAY);
                }
                break;

            // Sort then view and delete contacts
            case 2:
                contactView(contactList, &contactSize);
                break;

            // Search for contact
            case 3:
                if (contactSize > 0) {
                    char searchPrompt[PROMPT_SIZE], searchQuery[32];
                    u32 searchSize =
                        sizeof(searchQuery) / sizeof(searchQuery[0]);
                    sprintf(searchPrompt, "Search: ");
                    clear();
                    getStringInput(searchPrompt, searchQuery, searchSize);
                    i32 searchResult =
                        searchName(contactList, contactSize, searchQuery);
                    clear();
                    if (searchResult == -1) {
                        printf("No match found");
                        waitForInput();
                    } else {
                        printf("Match found:\n\nName: %s\nPhone Number: "
                               "%s\nAge: %u",
                               contactList[searchResult].name,
                               contactList[searchResult].phone,
                               contactList[searchResult].age);
                        waitForInput();
                    }
                } else {
                    clear();
                    printf("No contacts");
                    delay(STD_DELAY);
                }
                break;

            // Contact Age stats
            case 4:
                clear();
                if (contactSize > 0) {
                    i32 ageMin = contactList[0].age;
                    i32 ageMax = contactList[0].age;
                    f64 ageAverage = contactList[0].age;
                    for (i32 i = 1; i < contactSize; i++) {
                        ageAverage = ageAverage + contactList[i].age;
                        if (ageMin > contactList[i].age) {
                            ageMin = contactList[i].age;
                        }
                        if (ageMax < contactList[i].age) {
                            ageMax = contactList[i].age;
                        }
                    }
                    ageAverage = ageAverage / contactSize;
                    printf(
                        "Average Age: %.2f\nMinimum Age: %d\nMaximum Age: %d",
                        ageAverage, ageMin, ageMax);
                    waitForInput();
                } else {
                    printf("No contacts");
                    delay(STD_DELAY);
                }
                break;

            // Quit
            case 5:
                clear();
                printf("Quitting...");
                delay(STD_DELAY);
                return 0;
        }
    }
}
