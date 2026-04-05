#pragma once
#include <string>
#include <vector>
#include <map>
#include <sstream>

// Structs for internal use
struct Student {
    std::string first;
    std::string last;
    std::string id;
};

struct Assignment {
    std::string name;
    int points;
};

// Gradebook class
class Gradebook {
private:
    std::vector<Student> students;
    std::vector<Assignment> assignments;
    std::map<std::string, std::map<std::string, int>> grades;

public:
    void addStudent(const std::string& first, const std::string& last, const std::string& id);
    void addAssignment(const std::string& name, int points);
    void enterGrade(const std::string& id, const std::string& assignment, int score);
    std::string report() const;
};