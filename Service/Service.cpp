//
// Created by Alexandra on 6/23/2025.
//

#include "Service.h"
#include <cstring>
#include <algorithm>
#include <stdexcept>

void Service::addVolunteer(const std::string & name , const std::string & email ,
    const std::vector<std::string> & interests)
{
    if (name.empty() || email.empty()) {
        throw runtime_error("Invalid volunteer data!");
    }

    Volunteer volunteer(name, email, interests, "null");
    this->repository.addVolunteer(volunteer);
    this->notify();
}

void Service::assignVolunteer(const std::string & name , const std::string & email , Department * department)
{
    this->repository.assignVolunteer(name, email, department);
    this->notify();
}

Department * Service::getDepartment(int index)
{
    return this->repository.getDepartment(index);
}

std::vector<Department> & Service::getDepartments()
{
    return this->repository.getDepartments();
}

std::vector<Volunteer> & Service::getVolunteers()
{
    return this->repository.getVolunteers();

}
vector<pair<string, int>> Service::getDepartmentsWithVolunteerCount() {
    vector<pair<string, int>> departments;
    for (const auto& department : this->getDepartments()) {
        int cnt = 0;
        for (const auto& volunteer : this->getVolunteers()) {
            if (volunteer.getDepartment() == &department) {
                cnt++;
            }
        }
        departments.emplace_back(department.getName(), cnt);
    }

    std::sort(departments.begin(), departments.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        return a.second > b.second;
    });

    return departments;
}
std::vector<Volunteer> Service::getUnassignedVolunteersSorted() {
    std::vector<Volunteer> unassignedVolunteers;
    for (const auto& volunteer : this->getVolunteers()) {
        if (volunteer.getDepartment() == nullptr) {
            unassignedVolunteers.push_back(volunteer);
        }
    }

    std::sort(unassignedVolunteers.begin(), unassignedVolunteers.end(), [](const Volunteer& a, const Volunteer& b) {
        return a.getName() < b.getName();
    });

    return unassignedVolunteers;
}
std::vector<Volunteer> Service::getVolunteersForDepartmentSorted(Department* department) {
    std::vector<Volunteer> departmentVolunteers;
    for (const auto& volunteer : this->getVolunteers()) {
        if (volunteer.getDepartment() == department) {
            departmentVolunteers.push_back(volunteer);
        }
    }

    std::sort(departmentVolunteers.begin(), departmentVolunteers.end(), [](const Volunteer& a, const Volunteer& b) {
        return a.getName() < b.getName();
    });

    return departmentVolunteers;
}
std::vector<Volunteer> Service::getTopSuitableVolunteers(Department* department, int topCount) {
    std::vector<Volunteer> unassignedVolunteers;
    for (const auto& volunteer : this->getVolunteers()) {
        if (volunteer.getDepartment() == nullptr) {
            unassignedVolunteers.push_back(volunteer);
        }
    }

    std::sort(unassignedVolunteers.begin(), unassignedVolunteers.end(), [department](const Volunteer& a, const Volunteer& b) {
        int scoreA = 0, scoreB = 0;

        for (const auto& interest : a.getInterests()) {
            if (strstr(department->getDescription().c_str(), interest.c_str())) {
                scoreA++;
            }
        }
        for (const auto& interest : b.getInterests()) {
            if (strstr(department->getDescription().c_str(), interest.c_str())) {
                scoreB++;
            }
        }

        return scoreA > scoreB;
    });

    if (unassignedVolunteers.size() > topCount) {
        unassignedVolunteers.resize(topCount);
    }

    return unassignedVolunteers;
}