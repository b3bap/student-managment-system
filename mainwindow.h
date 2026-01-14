#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "student.h"

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addButton_clicked();

    void on_deleteButton_clicked();

    void on_changeButton_clicked();

    void on_findButton_clicked();

    void on_saveButton_clicked();

    void on_exitButton_clicked();

private:
    Ui::MainWindow *ui;

    QList<Student>studentsList;
    void addStudent(const Student& student);
    void refreshTable();
};
#endif // MAINWINDOW_H
