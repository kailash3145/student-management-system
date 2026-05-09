#include<iostream>
#include<fstream>
#include<string>

using namespace std;

struct Student
{
    int id;
    string name;
    int age;
    string dept;
    float marks;
};

void addStudent()
{
    Student s;

    ofstream file("students.txt", ios::app);

    cout<<"\nEnter ID: ";
    cin>>s.id;

    cin.ignore();

    cout<<"Enter Name: ";
    getline(cin, s.name);

    cout<<"Enter Age: ";
    cin>>s.age;

    cin.ignore();

    cout<<"Enter Department: ";
    getline(cin, s.dept);

    cout<<"Enter Marks: ";
    cin>>s.marks;

    file<<s.id<<"|"
        <<s.name<<"|"
        <<s.age<<"|"
        <<s.dept<<"|"
        <<s.marks<<endl;

    file.close();

    cout<<"\nStudent Added Successfully\n";
}

void displayStudents()
{
    ifstream file("students.txt");

    string line;

    cout<<"\nStudent Records\n\n";

    while(getline(file, line))
    {
        cout<<line<<endl;
    }

    file.close();
}

void updateStudent()
{
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    int searchId;
    bool found = false;

    cout<<"\nEnter ID to Update: ";
    cin>>searchId;

    Student s;

    while(file>>s.id)
    {
        file.ignore();

        getline(file, s.name, '|');

        file>>s.age;
        file.ignore();

        getline(file, s.dept, '|');

        file>>s.marks;
        file.ignore();

        if(s.id == searchId)
        {
            found = true;

            cin.ignore();

            cout<<"Enter New Name: ";
            getline(cin, s.name);

            cout<<"Enter New Age: ";
            cin>>s.age;

            cin.ignore();

            cout<<"Enter New Department: ";
            getline(cin, s.dept);

            cout<<"Enter New Marks: ";
            cin>>s.marks;
        }

        temp<<s.id<<"|"
            <<s.name<<"|"
            <<s.age<<"|"
            <<s.dept<<"|"
            <<s.marks<<endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if(found)
        cout<<"\nStudent Updated\n";
    else
        cout<<"\nStudent Not Found\n";
}

void deleteStudent()
{
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    int searchId;
    bool found = false;

    cout<<"\nEnter ID to Delete: ";
    cin>>searchId;

    Student s;

    while(file>>s.id)
    {
        file.ignore();

        getline(file, s.name, '|');

        file>>s.age;
        file.ignore();

        getline(file, s.dept, '|');

        file>>s.marks;
        file.ignore();

        if(s.id == searchId)
        {
            found = true;
            continue;
        }

        temp<<s.id<<"|"
            <<s.name<<"|"
            <<s.age<<"|"
            <<s.dept<<"|"
            <<s.marks<<endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if(found)
        cout<<"\nStudent Deleted\n";
    else
        cout<<"\nStudent Not Found\n";
}

int main()
{
    int choice;

    while(true)
    {
        cout<<"\n===== Student Management System =====\n";

        cout<<"1. Add Student\n";
        cout<<"2. Display Students\n";
        cout<<"3. Update Student\n";
        cout<<"4. Delete Student\n";
        cout<<"5. Exit\n";

        cout<<"\nEnter Choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                updateStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                return 0;

            default:
                cout<<"\nInvalid Choice\n";
        }
    }

    return 0;
}
