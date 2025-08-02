#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define CLEAR "cls"
#else
#define CLEAR "clear"
#endif

// Function declarations
void introduction();
void readingPractice(const char *username);
void writingPractice();
void displayReadingPassage();
void saveReadingToFile();
void saveReadingQuestionsMCQ();
void readingQuizMCQ(const char *username);
void displayWritingTasks();
void saveWritingToFile();
void writeUserWritingAnswer();
void giveFeedback(const char *answer);
void viewReadingScores();
void viewWrittenResponses();

int main() {
    int choice;
    char username[100];

    printf("\nEnter your name: ");
    scanf("%s", username);

    FILE *userFile = fopen("user_data.txt", "a");
    if (userFile != NULL) {
        fprintf(userFile, "User: %s\n", username);
        fclose(userFile);
    }

    while (1) {
        system(CLEAR);
        printf("\n==== Welcome to Your Mentor, %s ====\n", username);
        printf("1. Introduction to IELTS\n");
        printf("2. Reading Practice\n");
        printf("3. Writing Practice\n");
        printf("4. View Reading Scores\n");
        printf("5. View Written Responses\n");
        printf("6. Listening (Coming Soon)\n");
        printf("7. Speaking (Coming Soon)\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                introduction();
                break;
            case 2:
                readingPractice(username);
                break;
            case 3:
                writingPractice();
                break;
            case 4:
                viewReadingScores();
                break;
            case 5:
                viewWrittenResponses();
                break;
            case 6:
            case 7:
                printf("\nThis feature is under development.\n");
                break;
            case 8:
                printf("\nThank you for using Your Mentor. Best of luck for your IELTS!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }

        printf("\nPress Enter to continue...");
        getchar();
        getchar();
    }
    return 0;
}

void introduction() {
    printf("\nIntroduction to IELTS\n");
    printf("The IELTS exam consists of four sections: Listening, Reading, Writing, and Speaking.\n");
    printf("- Reading: 3 passages with 40 questions.\n");
    printf("- Writing: Task 1 (graph/letter), Task 2 (essay).\n");
}

void readingPractice(const char *username) {
    printf("\n=== IELTS Reading Practice ===\n");
    displayReadingPassage();
    saveReadingToFile();
    saveReadingQuestionsMCQ();
    readingQuizMCQ(username);
}

void displayReadingPassage() {
    printf("\nPassage: The Rise of Artificial Intelligence\n");
    printf("Artificial Intelligence (AI) has transformed various industries, from healthcare to finance.\n");
    printf("With machine learning algorithms, AI can analyze vast amounts of data and provide insights.\n");
    printf("However, concerns about data privacy and job displacement remain key issues.\n");
}

void saveReadingToFile() {
    FILE *file = fopen("reading.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    fprintf(file, "Passage: The Rise of Artificial Intelligence\n");
    fprintf(file, "Artificial Intelligence (AI) has transformed various industries...\n");
    fclose(file);
}

void saveReadingQuestionsMCQ() {
    FILE *file = fopen("mcq_questions.txt", "w");
    if (file == NULL) {
        printf("Error creating questions file.\n");
        return;
    }
    const char *questions[] = {
        "1. Which industries has AI transformed?",
        "A. Fashion and Sports\nB. Agriculture and Music\nC. Healthcare and Finance\nD. Construction and Art\nAnswer: C",

        "2. What is a major concern about AI?",
        "A. Cost of development\nB. Battery consumption\nC. Data privacy and job loss\nD. Color themes\nAnswer: C",

        "3. How does AI provide insights?",
        "A. By guessing\nB. By reading books\nC. By machine learning on data\nD. By public opinion\nAnswer: C",

        "4. What are the ethical concerns with AI?",
        "A. Internet speed\nB. Screen size\nC. Privacy, surveillance, job impact\nD. Clothing styles\nAnswer: C",

        "5. How can AI be used in education?",
        "A. Creating games\nB. Personalizing learning and automating tasks\nC. Giving grades manually\nD. Blocking websites\nAnswer: B",

        "6. What technology does AI use to analyze data?",
        "A. Blockchain\nB. Machine Learning\nC. 5G\nD. IoT\nAnswer: B",

        "7. What does AI stand for?",
        "A. Automated Interface\nB. Artificial Information\nC. Artificial Intelligence\nD. Advanced Innovation\nAnswer: C",

        "8. Which field benefits the most from AI-based diagnosis?",
        "A. Education\nB. Fashion\nC. Healthcare\nD. Politics\nAnswer: C",

        "9. What is the goal of using AI in customer service?",
        "A. Replace all humans\nB. Make calls\nC. Provide 24/7 support\nD. Send emails\nAnswer: C",

        "10. What risk is associated with AI replacing human jobs?",
        "A. Traffic\nB. Economic inequality\nC. Cold weather\nD. Screen brightness\nAnswer: B"
    };

    for (int i = 0; i < sizeof(questions)/sizeof(questions[0]); i++) {
        fprintf(file, "%s\n", questions[i]);
    }
    fclose(file);
}

void readingQuizMCQ(const char *username) {
    FILE *file = fopen("mcq_questions.txt", "r");
    if (file == NULL) {
        printf("Error reading questions file.\n");
        return;
    }
    char line[256], userAnswer, correctAnswer;
    int score = 0, questionCount = 0;
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Answer:") == NULL && strlen(line) > 1) {
            printf("%s", line);
        }
        if (strncmp(line, "Answer:", 7) == 0) {
            correctAnswer = line[8];
            printf("Your answer (A/B/C/D): ");
            scanf(" %c", &userAnswer);
            if (userAnswer == correctAnswer) {
                printf("Correct!\n\n");
                score++;
            } else {
                printf("Incorrect. Correct answer is %c.\n\n", correctAnswer);
            }
            questionCount++;
        }
    }
    fclose(file);
    printf("You scored %d out of %d.\n", score, questionCount);

    FILE *scoreFile = fopen("reading_scores.txt", "a");
    if (scoreFile != NULL) {
        fprintf(scoreFile, "%s: %d/%d\n", username, score, questionCount);
        fclose(scoreFile);
    }
}

void writingPractice() {
    printf("\n=== IELTS Writing Practice ===\n");
    displayWritingTasks();
    saveWritingToFile();
    writeUserWritingAnswer();
}

void displayWritingTasks() {
    printf("\nTask 1: Describe the transformation of a small island with tourist facilities.\n");
    printf("Task 2: Technology makes life easier vs more complex Discuss.\n");
    printf("Task 3: Online shopping: advantages and disadvantages.\n");
    printf("Task 4: Academic vs real-life skills in education,you Agree or disagree?\n");
}

void saveWritingToFile() {
    FILE *file = fopen("writing.txt", "w");
    if (file != NULL) {
        fprintf(file, "Writing tasks saved.\n");
        fclose(file);
    }
}

void writeUserWritingAnswer() {
    FILE *file = fopen("user_written_answers.txt", "a");
    if (file == NULL) {
        printf("Error saving your answer.\n");
        return;
    }
    char answer[1000] = "";
    getchar();
    printf("\nWrite your answer below (end with 'END' on a new line):\n");
    char line[256];
    while (fgets(line, sizeof(line), stdin)) {
        if (strncmp(line, "END", 3) == 0) break;
        fputs(line, file);
        strcat(answer, line);
    }
    fclose(file);
    giveFeedback(answer);
}

void giveFeedback(const char *answer) {
    printf("\n=== Feedback ===\n");
    int wordCount = 0;
    for (int i = 0; answer[i]; i++) {
        if (answer[i] == ' ' || answer[i] == '\n') wordCount++;
    }
    printf("Word Count: %d\n", wordCount);
    if (wordCount < 150) {
        printf("Your answer is too short. Aim for at least 150 words.\n");
    } else if (wordCount < 250) {
        printf("Good job! Try adding more depth and examples.\n");
    } else {
        printf("Excellent! You've written a well-developed response.\n");
    }
}

void viewReadingScores() {
    FILE *file = fopen("reading_scores.txt", "r");
    if (file == NULL) {
        printf("No reading scores recorded yet.\n");
        return;
    }
    char line[256];
    printf("\n=== Previous Reading Scores ===\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

void viewWrittenResponses() {
    FILE *file = fopen("user_written_answers.txt", "r");
    if (file == NULL) {
        printf("No written responses saved yet.\n");
        return;
    }
    char line[256];
    printf("\n=== Saved Writing Responses ===\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}
