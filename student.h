#ifndef STUDENT_H
#define STUDENT_H

#include <QString>
#include <QList>

struct CourseScore {
    QString courseName;
    int score;
};

struct Student{
    int id;
    QString name;
    QString className;
    QString schoolName;
    QList<CourseScore> scores;
    double gpa;

    Student():id(0), gpa(0.0){}

    void calculateGPA(){
        if(scores.isEmpty()){
            gpa = 0.0;
                return;
        }
        double sum = 0.0;
        for (const auto &course:scores){
            sum += course.score;
        }
        gpa = sum / scores.size();
    }
    void addScore(const QString& course, int score){
        CourseScore cs;
        cs.courseName = course;
        cs.score = score;
        scores.append(cs);
        calculateGPA();
    }
};



#endif // STUDENT_H
