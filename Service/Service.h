//
// Created by Alexandra on 6/23/2025.
//

#ifndef SERVICE_H
#define SERVICE_H

#include "Repository.h"
#include "Observer.h"
class Service : public Subject{
private:
    Repository &repository;
public:
    Service(Repository &repository) : repository{repository}{}

    void addVolunteer(const std::string &name, const std::string &email, const std::vector<std::string> &interests);

    void assignVolunteer(const std::string &name, const std::string &email, Department *department);

    Department *getDepartment(int index);

    std::vector<Department> &getDepartments();

    std::vector<Volunteer> &getVolunteers();
    vector<pair<string, int>> getDepartmentsWithVolunteerCount();
    std::vector<Volunteer> getUnassignedVolunteersSorted();
    std::vector<Volunteer> getVolunteersForDepartmentSorted(Department * department);
    std::vector<Volunteer> getTopSuitableVolunteers(Department * department , int topCount);
};



#endif //SERVICE_H
