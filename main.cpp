#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Student
{
public:
    int roll;
    char name[50];
    int age;
    float marks;

    void input()
    {
        cout << "Enter Roll Number: ";
        cin >> roll;
        cin.ignore();

        cout << "Enter Name: ";
        cin.getline(name, 50);

        cout << "Enter Age: ";
        cin >> age;

        cout << "Enter Marks: ";
        cin >> marks;
    }

    void display()
    {
        cout << "\n---------------------------";
        cout << "\nRoll Number : " << roll;
        cout << "\nName        : " << name;
        cout << "\nAge         : " << age;
        cout << "\nMarks       : " << marks;
        cout << "\n---------------------------\n";
    }
};

void addStudent()
{
    Student s;
    ofstream file("students.dat", ios::binary | ios::app);

    s.input();
    file.write((char*)&s, sizeof(s));

    file.close();

    cout << "\nStudent Added Successfully!\n";
}

void displayStudents()
{
    Student s;
    ifstream file("students.dat", ios::binary);

    if(!file)
    {
        cout << "\nNo Records Found!\n";
        return;
    }

    while(file.read((char*)&s, sizeof(s)))
    {
        s.display();
    }

    file.close();
}

void searchStudent()
{
    Student s;
    int roll;
    bool found = false;

    cout << "Enter Roll Number to Search: ";
    cin >> roll;

    ifstream file("students.dat", ios::binary);

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.roll == roll)
        {
            s.display();
            found = true;
            break;
        }
    }

    file.close();

    if(!found)
        cout << "\nStudent Not Found!\n";
}

void updateStudent()
{
    Student s;
    int roll;
    bool found = false;

    cout << "Enter Roll Number to Update: ";
    cin >> roll;

    fstream file("students.dat", ios::binary | ios::in | ios::out);

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.roll == roll)
        {
            cout << "\nEnter New Details\n";
            s.input();

            file.seekp(-sizeof(s), ios::cur);
            file.write((char*)&s, sizeof(s));

            found = true;
            cout << "\nRecord Updated Successfully!\n";
            break;
        }
    }

    file.close();

    if(!found)
        cout << "\nStudent Not Found!\n";
}

void deleteStudent()
{
    Student s;
    int roll;
    bool found = false;

    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("students.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.roll != roll)
        {
            temp.write((char*)&s, sizeof(s));
        }
        else
        {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if(found)
        cout << "\nRecord Deleted Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n========== STUDENT MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);
    return 0;
}