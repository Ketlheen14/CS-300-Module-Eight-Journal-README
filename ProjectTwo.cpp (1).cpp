#include <iostream>     // Allows input and output
#include <fstream>      // Allows reading files
#include <sstream>      // Allows breaking CSV lines apart
#include <vector>       // Stores courses dynamically
#include <algorithm>    // Used for sorting

using namespace std;

// Stores all information for one course
struct Course {

    string courseNumber;            // Course ID such as CSCI200
    string courseTitle;             // Course title
    vector<string> prerequisites;   // List of prerequisites
};

// Removes extra spaces from data read from file
string trim(string text) {

    // Remove leading spaces
    while (!text.empty() && text.front() == ' ') {
        text.erase(text.begin());
    }

    // Remove trailing spaces
    while (!text.empty() && text.back() == ' ') {
        text.pop_back();
    }

    return text;    // Return cleaned text
}

// Loads courses from CSV file into vector
void loadCourses(string fileName, vector<Course>& courses) {

    ifstream file(fileName);    // Open file

    // Verify file opened correctly
    if (!file.is_open()) {
        cout << "Error: Could not open file." << endl;
        return;
    }

    courses.clear();    // Clear previous data

    string line;        // Stores one line from file

    // Read each line until end of file
    while (getline(file, line)) {

        stringstream ss(line);      // Break line apart
        string item;                // Current token
        vector<string> tokens;      // Holds CSV values

        // Separate line using commas
        while (getline(ss, item, ',')) {
            tokens.push_back(trim(item));
        }

        // Course must contain at least number and title
        if (tokens.size() >= 2) {

            Course course;  // Create new course object

            //Store course number from CSV file
            course.courseNumber = tokens[0];

            // Store course title from CSV file
            course.courseTitle = tokens[1];

            // Store prerequisites if they exist in the CSV file
            for (int i = 2; i < tokens.size(); i++) {

                // Remove any extra spaces from the prerequisite
                string prerequisite = trim(tokens[i]);

                // Only add the prerequisite if it is not blank
                if (!prerequisite.empty()) {

                    // Store the prerequisite for the current course 
                    course.prerequisites.push_back(prerequisite);
                }
            }

            // Add course object to course vector
            courses.push_back(course);
        }
    }

    // Close the file when finished reading data
    file.close(); 

    // Confirm that the courses were loaded successfully
    cout << courses.size()
        << " courses loaded successfully." << endl;
}

// Prints courses in alphanumeric order
void printCourseList(vector<Course> courses) {

    // Sort by course number in alphanumeric order using the course number
    sort(courses.begin(), courses.end(),
        [](Course a, Course b) {

            // Return true when the first course number comes before the second
            return a.courseNumber < b.courseNumber;
        });

    // Print a blank line to make it easier to read
    cout << endl;

    // Display heading before printing the course list
    cout << "Here is a sample schedule:" << endl;

    // Loop through every course stores in the vector
    for (Course course : courses) {

        // Print the course number followed by a comma and title 
        cout << course.courseNumber
            << ", "
            << course.courseTitle
            << endl;
    }
}

// Prints information for one course
void printCourseInformation(vector<Course> courses,
    string courseNumber) {

    // Convert user input to uppercase
    transform(courseNumber.begin(),
        courseNumber.end(),
        courseNumber.begin(),
        ::toupper);

    // Search through all courses
    for (Course course : courses) {

        // Check if the current course matches the user's input 
        if (course.courseNumber == courseNumber) {
            
            // print a blank line to make it easier to read 
            cout << endl;

            // Display the course number and course title 
            cout << course.courseNumber
                << ", "
                << course.courseTitle
                << endl;

            // Display the prerequisites heading
            cout << "Prerequisites: ";

            // Check if the course has any prerequisites 
            if (course.prerequisites.empty()) {

                // Print None if no prerequistes exist
                cout << "None";
            }
            else {

                // Loop through and print all prerequisites 
                for (int i = 0;
                    i < course.prerequisites.size();
                    i++) {

                    //Display the current prerequisite
                    cout << course.prerequisites[i];

                    // Print a comma between the prerequisites 
                    if (i < course.prerequisites.size() - 1) {
                        cout << ", ";
                    }
                }
            }

            // Move to the next line after printing prerequisites
            cout << endl;

            // Exit the function since the course was found 
            return;
        }
    }

    // Display message if the course number was not found
    cout << "Course not found." << endl;
}

int main() {

    vector<Course> courses;     // Create a vector to store all course info
    string fileName;            // Stores CSV file name used for loading course data
    int choice = 0;             // Store the user's menu selection

    // Display welcome message when program starts 
    cout << "Welcome to the course planner."
        << endl;

    // Continues displaying the menu until user chooses to exit
    while (choice != 9) {

        //print blank line for readability
        cout << endl;

        // Display menu options
        cout << "1. Load Data Structure" << endl;
        cout << "2. Print Course List" << endl;
        cout << "3. Print Course" << endl;
        cout << "9. Exit" << endl;
        cout << "What would you like to do? ";

        // Read user's menu selection
        cin >> choice;

        // Check for any invalid input such as letters intead of numbers
        if (cin.fail()) {

            // Clear the error state from the input stream 
            cin.clear();

            // Remove invalid characters from the input buffer
            cin.ignore(10000, '\n');

            // Inform the user that the input was invalid 
            cout << "Invalid input."
                << endl;

            // Return to the beginning of the menu loop
            continue;
        }

        // Option 1 - Load the course data from the CSV file
        if (choice == 1) {
            
            // Store the file name containing course information
            string fileName =
                "CS 300 ABCU_Advising_Program_Input.csv";

            // Load course data into the vector
            loadCourses(fileName, courses);
        }

        // Option 2 - Display all courses in alphanumeric order
        else if (choice == 2) {

            // Verify course data has been loaded
            if (courses.empty()) {

                cout << "Please load data first."
                    << endl;
            }
            else {

                // print the complete course list
                printCourseList(courses);
            }
        }

        // Option 3 - Display information for a specific course
        else if (choice == 3) {

            // Verify course data has been loaded
            if (courses.empty()) {

                cout << "Please load data first."
                    << endl;
            }
            else {

                //Store the course number entered by the user
                string courseNumber;

                // Prompt the user for the course number to search
                cout << "Enter course number: ";
                cin >> courseNumber;

                // Display the course information and prerequisites 
                printCourseInformation(courses,
                    courseNumber);
            }
        }

        // Option 9 - Exit the program
        else if (choice == 9) {

            //Display closing message to user
            cout << "Thank you for using the course planner!"
                << endl;
        }

        // Handle invalid menu options
        else {

            // Inform the user that the menu option is invalid
            cout << choice
                << " is not a valid option."
                << endl;
        }
    }

    return 0;   // End program successfully
}