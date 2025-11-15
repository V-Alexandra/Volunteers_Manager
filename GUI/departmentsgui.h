//
// Created by Alexandra on 6/23/2025.
//

#ifndef DEPARTMENTSGUI_H
#define DEPARTMENTSGUI_H

#include <QWidget>
#include "Service.h"


QT_BEGIN_NAMESPACE
namespace Ui { class departmentsgui; }
QT_END_NAMESPACE

class departmentsgui : public QWidget, public Observer {
Q_OBJECT
private:
    Service &service;

public:
    explicit departmentsgui(Service &service, QWidget *parent = nullptr);
    ~departmentsgui() override;
    void update() override;
    void updateList();


private:
    Ui::departmentsgui *ui;
};


#endif //DEPARTMENTSGUI_H
