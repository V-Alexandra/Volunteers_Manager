//
// Created by Alexandra on 6/23/2025.
//

// You may need to build the project (run Qt uic code generator) to get "ui_gui.h" resolved

#include "gui.h"
#include "ui_gui.h"
#include "utils.h"
#include <QMessageBox>


gui::gui(QWidget *parent) :
    QWidget(parent), ui(new Ui::gui) , service(nullptr), department(nullptr){
    ui->setupUi(this);
    this->makeConnections();
}

gui::~gui() {

    this->service->unregisterObserver(this);
    delete ui;
}

void gui::makeConnections()
{
    QObject::connect(this->ui->assignButton, &QPushButton::clicked, this, &gui::assignVolunteer);
    QObject::connect(this->ui->suitableButton, &QPushButton::clicked, this, &gui::showSuitable);
    QObject::connect(this->ui->unassignedButton, &QPushButton::clicked, this, &gui::updateUnassignedList);
    QObject::connect(this->ui->addButton, &QPushButton::clicked, this, &gui::addVolunteer);
}

void gui::init(Service * service , Department * department)
{
    this->service = service;
    this->department = department;

    this->service->registerObserver(this);

    this->setWindowTitle(QString::fromStdString(this->department->getName()));
    this->ui->descriptionLabel->setText(QString::fromStdString(this->department->getDescription()));
    this->update();
}

void gui::update()
{
    this->updateUnassignedList();
    this->updateVolunteersList();
}

void gui::updateVolunteersList()
{
    std::vector<Volunteer> departmentVolunteers = this->service->getVolunteersForDepartmentSorted(this->department);
    this->ui->volunteersWidget->clear();
    for (const auto& volunteer : departmentVolunteers) {
        this->ui->volunteersWidget->addItem(QString::fromStdString(volunteer.toString()));
    }

}

void gui::updateUnassignedList()
{
    std::vector<Volunteer> unassignedVolunteers = this->service->getUnassignedVolunteersSorted();
    this->ui->unassignedWidget->clear();
    for (const auto& volunteer : unassignedVolunteers) {
        this->ui->unassignedWidget->addItem(QString::fromStdString(volunteer.toString()));
    }
}

void gui::addVolunteer()
{
    string name = this->ui->nameEdit->text().toStdString();
    string email = this->ui->emailEdit->text().toStdString();
    vector<string> interests = tokenize(this->ui->interestsEdit->text().toStdString(), ',');

    try {
        this->service->addVolunteer(name, email, interests);
    } catch (const exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }

}

void gui::assignVolunteer()
{
    auto selectedVolunteer = this->ui->unassignedWidget->selectedItems()[0];
    if (selectedVolunteer == nullptr) {
        return;
    }
    string volunteerString = selectedVolunteer->text().toStdString();
    vector<string> volunteerTokens = tokenize(volunteerString, ',');

    this->service->assignVolunteer(volunteerTokens[0], volunteerTokens[1], this->department);
}

void gui::showSuitable()
{
    std::vector<Volunteer> topVolunteers = this->service->getTopSuitableVolunteers(this->department, 3);
    this->ui->unassignedWidget->clear();
    for (const auto& volunteer : topVolunteers) {
        this->ui->unassignedWidget->addItem(QString::fromStdString(volunteer.toString()));
    }

}
