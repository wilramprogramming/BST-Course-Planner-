#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <time.h>
#include <vector>

using namespace std;

//Course Structure

struct Course {
    string courseId;
    string title;
    vector<string> prerequisites;
};

// Trim spaces from both ends of a string
// (also removes \r, which Windows-style files leave at the end of each line)
string trim(string text) {
    // set start to 0
    unsigned int start = 0;
    // while start is less than the size of text and the character at start is a space
    while (start < text.size() && isspace(static_cast<unsigned char>(text[start]))) {
        // move start forward one character
        start++;
    }
    // set end to the size of text
    unsigned int end = text.size();
    // while end is larger than start and the character before end is a space
    while (end > start && isspace(static_cast<unsigned char>(text[end - 1]))) {
        // move end back one character
        end--;
    }
    // return the characters from start to end
    return text.substr(start, end - start);
}

// Convert a string to uppercase
string toUpper(string text) {
    // for each character in text
    for (unsigned int i = 0; i < text.size(); i++) {
        // convert the character to uppercase
        text[i] = toupper(static_cast<unsigned char>(text[i]));
    }
    // return text
    return text;
}

//Split a Line into Tokens

vector<string> splitLine(string line, char delimiter) {
    // create an empty vector of tokens
    vector<string> tokens;
    // set token to an empty string
    string token = "";
    // for each character in line
    for (unsigned int i = 0; i < line.size(); i++) {
        // if the character is the delimiter
        if (line[i] == delimiter) {
            // trim spaces from token and add it to tokens
            tokens.push_back(trim(token));
            // set token to an empty string
            token = "";
        // else
        } else {
            // add the character to the end of token
            token += line[i];
        }
    }
    // trim spaces from token and add it to tokens
    tokens.push_back(trim(token));
    // return tokens
    return tokens;
}

// //Print One Course

// void printCourse(Course course)
void printCourse(Course course){
    // print course courseNumber + ", " + course title
    cout << course.courseId << ", " << course.title << endl;
}

//Sort Courses by Course Number

// void sortCourses(Vector<Course> &courses)
void sortCourses(vector<Course> &courses){
    // for i from 0 to size of courses - 2
    for (unsigned int i = 0; i + 1 < courses.size(); i++) {
        // set min to i
        unsigned int min = i;
        // for j from i + 1 to size of courses - 1
        for (unsigned int j = i + 1; j < courses.size(); j++) {
            // if courses[j] courseNumber < courses[min] courseNumber
            if (courses[j].courseId.compare(courses[min].courseId) < 0) {
                // set min to j
                min = j;
            }
        }
        // if min is not equal to i
        if (min != i) {
            // swap courses[i] and courses[min]
            Course temp = courses[i];
            courses[i] = courses[min];
            courses[min] = temp;
        }
    }
}


/* sortCourses() is a selection sort. It puts the courses in alphanumeric order by course number, 
from lowest to highest (CSCI100, CSCI101, CSCI200 … MATH201).*/


// Binary Search Tree Structure
// Internal structure for tree node
struct Node {
    Course course;
    Node* left;
    Node* right;

    // default constructor
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // initialize with a course
    Node(Course aCourse) :
            Node() {
        course = aCourse;
    }

};

//============================================================================
// Binary Search Tree class definition
//============================================================================

class BinarySearchTree {

private:
    Node* root;

    void addNode(Node* node, Course course);
    void inOrder(Node* node);
    void deleteTree(Node* node);

public:
    BinarySearchTree();
    virtual ~BinarySearchTree();
    void InOrder();
    void Insert(Course course);
    void Clear();
    Course Search(string courseId);
};

/**
 * Default constructor
 */
BinarySearchTree::BinarySearchTree() {
    //root is equal to nullptr
    root = nullptr;
}

/**
 * Destructor
 */
BinarySearchTree::~BinarySearchTree() {
    // recurse from root deleting every node
    deleteTree(root);
}

// Delete every node below and including node (post-order: left, right, node)
void BinarySearchTree::deleteTree(Node* node) {
    // if node is not equal to nullptr
    if (node != nullptr) {
        // delete the left subtree
        deleteTree(node->left);
        // delete the right subtree
        deleteTree(node->right);
        // delete the node
        delete node;
    }
}

// Remove every course so the file can be loaded again
void BinarySearchTree::Clear() {
    // delete every node from root
    deleteTree(root);
    // root is equal to nullptr
    root = nullptr;
}

//Tree - Insert

void BinarySearchTree::Insert(Course course) {
    // if root equal to null ptr
    if(root == nullptr){
        // root is equal to new node course
        root = new Node(course);
        // else
    }else{
        // addNode(root, course)
        this->addNode(root, course);
    }   
}


void BinarySearchTree::addNode(Node* node, Course course) {
    // if node courseNumber is larger than course courseNumber
    if (node->course.courseId.compare(course.courseId) > 0){
        // if node left is equal to nullptr
        if (node->left == nullptr){
            // node left is equal to new node with course
            node->left = new Node(course);
        // else
        }else{
            // addNode(node left, course)
            this->addNode(node->left, course);
        }
    // else
    }else{
        // if node right is equal to nullptr
        if(node->right == nullptr){
            // node right is equal to new node with course
            node->right = new Node(course);
        // else
        }else{
            // addNode(node right, course)
            this->addNode(node->right, course);
        }
    }
}


// //Tree - Search

// Course Search(String courseNumber)
Course BinarySearchTree::Search(string courseId){
// set current node equal to root
Node* current = root;

// while current is not equal to nullptr
while (current != nullptr){
    // if current courseNumber is the same as courseNumber
    if(current->course.courseId.compare(courseId)== 0){
        // return current course
        return current->course;
    }
    // if courseNumber is smaller than current courseNumber
    if(courseId.compare(current->course.courseId) < 0){
        // current is equal to current left
        current = current->left;
    }else{
    // else current is equal to current right
    current = current->right;
    }
}

// return an empty Course
Course course;
return course;
}

//Tree - Print Sorted List

// void printCourseList(Tree<Course> courses)
void BinarySearchTree::InOrder() {
    // inOrder(root)
    inOrder(root);
}

// void inOrder(Node node)
void BinarySearchTree::inOrder(Node* node) {
    // if node is not equal to nullptr
    if (node != nullptr) {
        // inOrder(node left)
        inOrder(node->left);
        // printCourse(node course)
        printCourse(node->course);
        // inOrder(node right)
        inOrder(node->right);
    }
}

// An in-order traversal (left, node, right) visits the courses from lowest to highest course number, so the tree needs no separate sorting step.


// Open the File, Read and Parse Each Line, Check for Format Errors, Create Course Objects

//Tree - Load the File

// bool loadCourses(String fileName, Tree<Course> &courses)
bool loadCourses(string fileName, BinarySearchTree* courses) {
    cout << "Loading file " << fileName << endl;

    // open the file fileName for reading
    ifstream file(fileName);
    // if the file could not be opened
    if (!file.is_open()) {
        // print "Error: could not open file " + fileName
        cout << "Error: could not open file " << fileName << endl;
        // return false
        return false;
    }

    // set isValid to true
    bool isValid = true;
    // set lineNumber to 0
    int lineNumber = 0;
    // create an empty vector of Course objects called loaded
    vector<Course> loaded;
    string line;

    // while not at the end of the file
    // read the next line from the file
    while (getline(file, line)) {
        // increase lineNumber by 1
        lineNumber++;
        // if the line is empty
        if (trim(line).empty()) {
            // skip to the next line
            continue;
        }

        // set tokens to splitLine(line, ',')
        vector<string> tokens = splitLine(line, ',');

        // if tokens has fewer than 2 values
        if (tokens.size() < 2) {
            // print "Format error on line " + lineNumber
            cout << "Format error on line " << lineNumber
                 << ": course number and title are required" << endl;
            // set isValid to false
            isValid = false;
            // skip to the next line
            continue;
        }
        // if tokens[0] is empty or tokens[1] is empty
        if (tokens[0].empty() || tokens[1].empty()) {
            // print "Format error on line " + lineNumber
            cout << "Format error on line " << lineNumber
                 << ": course number or title is blank" << endl;
            // set isValid to false
            isValid = false;
            // skip to the next line
            continue;
        }

        // create a new Course object
        Course course;
        // set the course courseNumber to tokens[0]
        course.courseId = toUpper(tokens[0]);
        // set the course title to tokens[1]
        course.title = tokens[1];
        // for each token starting at tokens[2]
        for (unsigned int i = 2; i < tokens.size(); i++) {
            // if the token is not empty
            if (!tokens[i].empty()) {
                // add the token to the course prerequisites
                course.prerequisites.push_back(toUpper(tokens[i]));
            }
        }
        // Insert the course into courses
        courses->Insert(course);
        // add the course to loaded
        loaded.push_back(course);
    }
    // close the file
    file.close();

    // for each course in loaded
    for (unsigned int i = 0; i < loaded.size(); i++) {
        // for each prerequisite of the course
        for (unsigned int j = 0; j < loaded[i].prerequisites.size(); j++) {
            // if courses Search(prerequisite) is empty
            if (courses->Search(loaded[i].prerequisites[j]).courseId.empty()) {
                // print "Error: missing prerequisite " + prerequisite
                cout << "Error: missing prerequisite " << loaded[i].prerequisites[j]
                     << " for " << loaded[i].courseId << endl;
                // set isValid to false
                isValid = false;
            }
        }
    }
    // return isValid
    return isValid;
}

//Binary Search Tree
// void searchCourse(Tree<Course> courses, String courseNumber)
void searchCourse(BinarySearchTree* courses, string courseId) {
    // set course to courses Search(courseNumber)
    Course course = courses->Search(courseId);
    // if the course is empty
    if (course.courseId.empty()) {
        // print "Course " + courseNumber + " not found."
        cout << "Course " << courseId << " not found." << endl;
        // return
        return;
    }
    // print out the course information
    printCourse(course);
    // if the course has no prerequisites
    if (course.prerequisites.empty()) {
        // print "Prerequisites: None"
        cout << "Prerequisites: None" << endl;
    // else
    } else {
        cout << "Prerequisites: ";
        // for each prerequisite of the course, print its course number
        for (unsigned int i = 0; i < course.prerequisites.size(); i++) {
            // search the tree for the prerequisite
            Course prereq = courses->Search(course.prerequisites[i]);
            // put a separator between prerequisites
            if (i > 0) {
                cout << ", ";
            }
            // print the prerequisite course number and title
            cout << prereq.courseId << ", " << prereq.title;
        }
        cout << endl;
    }

}
//Main Menu

// void main()
int main() {
    // create an empty data structure called courses
    BinarySearchTree* courses;
    courses = new BinarySearchTree();
    // set dataLoaded to false
    bool dataLoaded = false;
    string fileName;
    string courseId;

    cout << "Welcome to the course planner." << endl;

    // set choice to 0
    int choice = 0;
    // while choice is not equal to 9
    while (choice != 9) {
        // print the menu
        cout << endl;
        cout << "   1. Load Data Structure." << endl;
        cout << "   2. Print Course List." << endl;
        cout << "   3. Print Course." << endl;
        cout << "   9. Exit" << endl;
        cout << endl;
        // print "What would you like to do? "
        cout << "What would you like to do? ";
        // read choice from the user
        cin >> choice;

        // if the user typed something that is not a number
        if (cin.fail()) {
            // clear the er<ror and throw away the bad input
            cin.clear();
            cin.ignore(10000, '\n');
            // set choice to 0 so it is treated as an invalid option
            choice = 0;
        }

        switch (choice) {

        // if choice is 1
        case 1:
            // print "Enter the file name: "
            cout << "Enter the file name: ";
            // read fileName from the user
            cin >> fileName;
            // clear courses
            courses->Clear();
            // set dataLoaded to loadCourses(fileName, courses)
            dataLoaded = loadCourses(fileName, courses);
            // if dataLoaded is false
            if (!dataLoaded) {
                // print "The file has errors. Data was not loaded."
                cout << "The file has errors. Data was not loaded." << endl;
                courses->Clear();
            } else {
                cout << "Courses loaded successfully." << endl;
            }
            break;

        // else if choice is 2
        case 2:
            // if dataLoaded is false
            if (!dataLoaded) {
                // print "Please load the data first (option 1)."
                cout << "Please load the data first (option 1)." << endl;
            // else
            } else {
                cout << "Here is a sample schedule:" << endl;
                cout << endl;
                // printCourseList(courses)
                courses->InOrder();
            }
            break;

        // else if choice is 3
        case 3:
            // if dataLoaded is false
            if (!dataLoaded) {
                // print "Please load the data first (option 1)."
                cout << "Please load the data first (option 1)." << endl;
            // else
            } else {
                // print "What course do you want to know about? "
                cout << "What course do you want to know about? ";
                // read courseNumber from the user
                cin >> courseId;
                // convert courseNumber to uppercase
                courseId = toUpper(courseId);
                // searchCourse(courses, courseNumber)
                searchCourse(courses, courseId);
            }
            break;

        // else if choice is 9
        case 9:
            // print "Thank you for using the course planner!"
            cout << "Thank you for using the course planner!" << endl;
            break;

        // else
        default:
            // print choice + " is not a valid option."
            cout << choice << " is not a valid option." << endl;
            break;
        }
    }

    // free the memory used by the tree
    delete courses;

    return 0;
}
