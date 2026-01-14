#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "student.h"
#include <QFile>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}
void MainWindow::refreshTable()
{
    // Очищаем таблицу
    ui->tW->clearContents();
    ui->tW->setRowCount(0);

    // Если список пуст - выходим
    if (studentsList.isEmpty()) {
        return;
    }

    // Заполняем таблицу данными
    for (int i = 0; i < studentsList.size(); ++i) {
        const Student& student = studentsList[i];

        // Добавляем строку
        int row = ui->tW->rowCount();
        ui->tW->insertRow(row);

        // ID (столбец 0)
        QTableWidgetItem* idItem = new QTableWidgetItem(QString::number(student.id));
        ui->tW->setItem(row, 0, idItem);

        // Имя (столбец 1)
        QTableWidgetItem* nameItem = new QTableWidgetItem(student.name);
        ui->tW->setItem(row, 1, nameItem);

        // Группа (столбец 2)
        QTableWidgetItem* groupItem = new QTableWidgetItem(student.className);
        ui->tW->setItem(row, 2, groupItem);

        // Школа (столбец 3)
        QTableWidgetItem* schoolItem = new QTableWidgetItem(student.schoolName);
        ui->tW->setItem(row, 3, schoolItem);

        // Курсы и оценки
        QString courses, scores;
        for (const auto& courseScore : student.scores) {
            courses += courseScore.courseName + "/";
            scores += QString::number(courseScore.score) + "/";
        }

        // Убираем последний "/"
        if (!courses.isEmpty()) courses.chop(1);
        if (!scores.isEmpty()) scores.chop(1);

        // Курсы (столбец 4)
        QTableWidgetItem* coursesItem = new QTableWidgetItem(courses);
        ui->tW->setItem(row, 4, coursesItem);

        // Оценки (столбец 5)
        QTableWidgetItem* scoresItem = new QTableWidgetItem(scores);
        ui->tW->setItem(row, 5, scoresItem);

        // GPA (столбец 6)
        QTableWidgetItem* gpaItem = new QTableWidgetItem(QString::number(student.gpa, 'f', 2));
        ui->tW->setItem(row, 6, gpaItem);
    }

    // Автоматически подгоняем ширину столбцов
    ui->tW->resizeColumnsToContents();
}
MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::addStudent(const Student& student)
{
    // Добавляем студента в список
    studentsList.append(student);

    // Обновляем таблицу
    refreshTable();
}

void MainWindow::on_addButton_clicked()
{
    QString name = ui->NameEdit->text();
    QString idStr = ui ->IdEdit->text();
    QString group = ui ->GroupEdit->text();
    QString school = ui->SchoolEdit->text();

    bool idOk;
    int id = idStr.toInt(&idOk);

    QString course1 = ui->MathComboBox->currentText();
    QString course2 = ui->PhysicsComboBox->currentText();
    QString course3 = ui->ChiniseComboBox->currentText();

    QString score1Str = ui->MathGradeEdit->text();
    QString score2Str = ui->PhysicsGradeEdit->text();
    QString score3Str = ui->MathGradeEdit->text();

    bool ok1,ok2,ok3;
    int score1 = score1Str.toInt(&ok1);
    int score2 = score2Str.toInt(&ok2);
    int score3 = score3Str.toInt(&ok3);

    Student student;
    student.id = id;
    student.name = name;
    student.className = group;
    student.schoolName = school;

    student.addScore(course1,score1);
    student.addScore(course2,score2);
    student.addScore(course2,score3);

    student.calculateGPA();

    addStudent(student);

    ui->NameEdit->clear();
    ui->IdEdit->clear();
    ui->GroupEdit->clear();
    ui->SchoolEdit->clear();
    ui->MathGradeEdit->clear();
    ui->PhysicsGradeEdit->clear();
    ui->ChiniseGradeEdit->clear();


}


void MainWindow::on_deleteButton_clicked()
{

}


void MainWindow::on_changeButton_clicked()
{

}


void MainWindow::on_findButton_clicked()
{

}


void MainWindow::on_saveButton_clicked()
{

}


void MainWindow::on_exitButton_clicked()
{

}

