#include <QApplication>
#include <QPushButton>
#include "gui.h"
#include "departmentsgui.h"
int main(int argc , char * argv[])
{
    QApplication a(argc, argv);
    string departmentsFile = "departments.txt";
    string volunteersFile = "volunteers.txt";
    Repository repository{departmentsFile, volunteersFile};
    Service service{repository};

    auto department = service.getDepartments();
    auto guis = new gui[department.size()];
    for (int i = 0;i < department.size();i++)
    {
        guis[i].init(&service, service.getDepartment(i));
        guis[i].show();
    }

    departmentsgui departmentsgui(service);
    departmentsgui.show();
    return QApplication::exec();
}