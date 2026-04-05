#include "Gradebook.h"

// Add a new student
void Gradebook::addStudent(const std::string& first, const std::string& last, const std::string& id) {
    students.push_back({ first, last, id });
}

// Add a new assignment
void Gradebook::addAssignment(const std::string& name, int points) {
    assignments.push_back({ name, points });
}

// Record a grade for a student
void Gradebook::enterGrade(const std::string& id, const std::string& assignment, int score) {
    grades[id][assignment] = score;
}

// Generate formatted report
std::string Gradebook::report() const {
    std::stringstream ss;
    ss << "Last_Name,First_Name,Student_Id";

    for (const auto& a : assignments) {
        ss << "," << a.name;
    }
    ss << "\n";

    for (const auto& s : students) {
        ss << s.last << "," << s.first << "," << s.id;
        for (const auto& a : assignments) {
            if (grades.count(s.id) && grades.at(s.id).count(a.name)) {
                ss << "," << grades.at(s.id).at(a.name);
            }
            else {
                ss << ",none";
            }
        }
        ss << "\n";
    }

    return ss.str();
}