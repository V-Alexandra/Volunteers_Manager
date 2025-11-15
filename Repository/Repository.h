//
// Created by Alexandra on 6/23/2025.
//

#ifndef REPOSITORY_H
#define REPOSITORY_H

#include "Volunteer.h"
#include <vector>
using namespace std;
class Repository {
private:
    vector<Volunteer> volunteers;
    vector<Department> departments;
    string departmentsFile;
    string volunteersFile;
public:
    Repository(const string &departmentsFile, const string &volunteersFile);
    ~Repository()=default;

    void addVolunteer(const Volunteer &volunteer);
    void assignVolunteer(const string &name, const string &email, Department *department);

    Department *getDepartment(int index);
    vector<Department> &getDepartments();
    vector<Volunteer> &getVolunteers();

private:
    void linkVolunteersToDepartments();
    void loadDepartments();
    void loadVolunteers();
    void saveDepartments();
    void saveVolunteers();

};



#endif //REPOSITORY_H
