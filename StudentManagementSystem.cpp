#include <iostream>
using namespace std;

class Student {
private:
    string name;
    int id;
    float grade;
    static int CountStudent;

public:
    friend void updateGrade(Student &s, float newGrade);

    Student() {
        name = "Yasmin";
        id = 2401554;
        grade = 0.0;
        CountStudent++;
    }

    Student(string n, int i, float g) {
        name = n;
        id = i;
        grade = g;
        CountStudent++;
    }

    ~Student() {
        CountStudent--;
        cout << "Destructor called. Remaining students: " << CountStudent << endl;
    }

    void setGrade(float g) {
        if (g >= 0 && g <= 100)
            grade = g;
        else
            cout << "Invalid grade!" << endl;
    }

    void setName(string n) {
        name = n;
    }

    void setId(int i) {
        id = i;
    }

    float getGrade() {
        return grade;
    }

    string getName() {
        return name;
    }

    int getId() {
        return id;
    }

    void displayInfo() {
        cout << "\nStudent name: " << name << endl;
        cout << "Student ID: " << id << endl;
        cout << "Student grade: " << grade << endl;
    }

    static int getTotalStudents() {
        return CountStudent;
    }
};

int Student::CountStudent = 0;

void updateGrade(Student &s, float newGrade) {
    cout << "\nUpdating grade for " << s.getName() << "..." << endl;
    s.setGrade(newGrade);
    cout << "New grade: " << s.getGrade() << endl;
}

class Instructor {
private:
    string name;
    int instructorId;

public:
    Instructor() {
        name = "Default Instructor";
        instructorId = 0;
    }

    Instructor(string nn, int inst) {
        name = nn;
        instructorId = inst;
    }

    void displayInstructorInfo() {
        cout << "\nInstructor name: " << name << endl;
        cout << "Instructor ID: " << instructorId << endl;
    }

    void updateStudentGrade(Student &s, float newGrade) {
        cout << "\nInstructor " << name << " is updating " << s.getName() << "'s grade..." << endl;
        s.setGrade(newGrade);
        cout << "Grade updated to: " << s.getGrade() << endl;
    }
};

class GraduateStudent : public Student {
private:
    string researchTopic;

public:
    GraduateStudent(string n, int i, float g, string topic)
        : Student(n, i, g), researchTopic(topic) {}

    void displayResearchInfo() {
        displayInfo();
        cout << "Research topic: " << researchTopic << endl;
    }
};

int main() {
    Student s1;
    s1.displayInfo();

    Student s2("Ali", 12345, 85.5);
    s2.displayInfo();

    cout << "\nTotal students: " << Student::getTotalStudents() << endl;

    updateGrade(s2, 92.3);

    Instructor inst("Dr. Ahmed", 501);
    inst.displayInstructorInfo();

    inst.updateStudentGrade(s1, 77.5);

    GraduateStudent gs("Sara", 7777, 88.5, "AI in Healthcare");
    gs.displayResearchInfo();

    cout << "\nTotal students now: " << Student::getTotalStudents() << endl;

    return 0;
}
