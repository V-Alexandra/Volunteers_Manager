//
// Created by Alexandra on 6/23/2025.
//

#ifndef GUI_H
#define GUI_H

#include <QWidget>
#include "Service.h"
#include "Observer.h"
QT_BEGIN_NAMESPACE
namespace Ui { class gui; }
QT_END_NAMESPACE

class gui : public QWidget , public Observer {
Q_OBJECT
private:
    Service *service;
    Department *department;
public:
    explicit gui(QWidget *parent = nullptr);
    ~gui() override;

    void makeConnections();
    void init(Service *service, Department *department);
    void update() override;
    void updateVolunteersList();
    void updateUnassignedList();
    void addVolunteer();
    void assignVolunteer();
    void showSuitable();


private:
    Ui::gui *ui;
};


#endif //GUI_H
