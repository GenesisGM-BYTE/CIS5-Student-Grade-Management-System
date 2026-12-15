// CIS 5 Final Project
// Programming Concepts and Methodology I
// Moreno Valley College, Fall 2026
// Student name: Genesis Martinez
//
// Write your program in this file. Your program must use variables,
// if/else, a loop, functions, at least one array, a pointer, a
// reference, std::string, a struct, iostream, iomanip (including setw),
// and one additional library from Week 15: fstream, cctype, or rand.
// Classes, the vector container, and images are not allowed.

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>

using namespace std;

struct Student
{
    string name;
    int score;
};

// Function Prototypes
void getStudents(Student students[], int size);

void displayStudents(Student students[], int size);

void calculateAverage(Student students[],
                      int size,
                      double& average);

Student* findHighest(Student students[], int size);

Student* findLowest(Student students[], int size);

void saveReport(Student students[],
                int size,
                double average,
                Student* highestStudent,
                Student* lowestStudent);

int main()
{
    cout << "===================================" << endl;
    cout << "Student Grade Management System" << endl;
    cout << "===================================" << endl;

    const int SIZE = 5;

    Student students[SIZE];

    double average = 0.0;

    Student* highestStudent;
    Student* lowestStudent;

    // Input student data
    getStudents(students, SIZE);

    // Display report
    displayStudents(students, SIZE);

    // Calculate average
    calculateAverage(students, SIZE, average);

    cout << "\nAverage Score: "
         << fixed
         << setprecision(1)
         << average
         << endl;

    // Find highest and lowest scores
    highestStudent = findHighest(students, SIZE);
    lowestStudent = findLowest(students, SIZE);

    cout << "\nHighest Score:" << endl;
    cout << highestStudent->name
         << " - "
         << highestStudent->score
         << endl;

    cout << "\nLowest Score:" << endl;
    cout << lowestStudent->name
         << " - "
         << lowestStudent->score
         << endl;

    // Save report to file
    saveReport(students,
               SIZE,
               average,
               highestStudent,
               lowestStudent);

    cout << "\nReport saved to report.txt" << endl;

    return 0;
}

// Collect student information
void getStudents(Student students[], int size)
{
    for(int i = 0; i < size; i++)
    {
        cout << "\nStudent " << i + 1 << endl;

        cout << "Enter name: ";
        getline(cin, students[i].name);

        cout << "Enter score: ";
        cin >> students[i].score;

        cin.ignore();

        if(students[i].score < 0)
        {
            students[i].score = 0;
        }
        else if(students[i].score > 100)
        {
            students[i].score = 100;
        }
    }
}

// Display formatted report
void displayStudents(Student students[], int size)
{
    cout << "\n\nStudent Report\n";
    cout << "----------------------------------" << endl;

    cout << left
         << setw(20) << "Name"
         << setw(10) << "Score"
         << endl;

    cout << "----------------------------------" << endl;

    for(int i = 0; i < size; i++)
    {
        cout << left
             << setw(20) << students[i].name
             << setw(10) << students[i].score
             << endl;
    }

    cout << "----------------------------------" << endl;
}

// Uses reference parameter
void calculateAverage(Student students[],
                      int size,
                      double& average)
{
    int total = 0;

    for(int i = 0; i < size; i++)
    {
        total += students[i].score;
    }

    average = static_cast<double>(total) / size;
}

// Uses pointer
Student* findHighest(Student students[], int size)
{
    Student* highest = &students[0];

    for(int i = 1; i < size; i++)
    {
        if(students[i].score > highest->score)
        {
            highest = &students[i];
        }
    }

    return highest;
}

// Uses pointer
Student* findLowest(Student students[], int size)
{
    Student* lowest = &students[0];

    for(int i = 1; i < size; i++)
    {
        if(students[i].score < lowest->score)
        {
            lowest = &students[i];
        }
    }

    return lowest;
}

// Uses fstream
void saveReport(Student students[],
                int size,
                double average,
                Student* highestStudent,
                Student* lowestStudent)
{
    ofstream outputFile("report.txt");

    outputFile << "Student Report\n";
    outputFile << "----------------------------------\n";

    outputFile << left
               << setw(20) << "Name"
               << setw(10) << "Score"
               << endl;

    outputFile << "----------------------------------\n";

    for(int i = 0; i < size; i++)
    {
        outputFile << left
                   << setw(20) << students[i].name
                   << setw(10) << students[i].score
                   << endl;
    }

    outputFile << "----------------------------------\n";

    outputFile << fixed
               << setprecision(1)
               << "Average Score: "
               << average
               << endl;

    outputFile << endl;

    outputFile << "Highest Score: "
               << highestStudent->name
               << " - "
               << highestStudent->score
               << endl;

    outputFile << "Lowest Score: "
               << lowestStudent->name
               << " - "
               << lowestStudent->score
               << endl;

    outputFile.close();
}
