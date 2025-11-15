//
// Created by Alexandra on 6/23/2025.
//

// You may need to build the project (run Qt uic code generator) to get "ui_departmentsgui.h" resolved

#include "departmentsgui.h"
#include "ui_departmentsgui.h"


departmentsgui::departmentsgui(Service &service,QWidget *parent) :
    QWidget(parent), ui(new Ui::departmentsgui), service(service) {
    ui->setupUi(this);
    this->service.registerObserver(this);

    this->setWindowTitle("Departments Overview");
    this->updateList();
}

departmentsgui::~departmentsgui() {
    delete ui;
}

void departmentsgui::update()
{
    this->updateList();
}

void departmentsgui::updateList()
{
    vector<pair<string, int>> departments = this->service.getDepartmentsWithVolunteerCount();

    this->ui->departmentsList->clear();
    for (const auto& department : departments) {
        string departmentString = department.first + " - " + to_string(department.second) + " volunteers";
        this->ui->departmentsList->addItem(QString::fromStdString(departmentString));
    }
}
