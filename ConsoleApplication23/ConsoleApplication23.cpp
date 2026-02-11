#include <iostream>
#include <thread>
#include <mutex>
#include <fstream>
#include <vector>
#include <windows.h>

using namespace std;

mutex m;
ofstream file;

const int N = 3;

class Student
{
private:
    string fullName;
    int age;
    string university;
    double averageGrade;

public:
    Student(string name, int a, string uni, double grade)
    {
        fullName = name;
        age = a;
        university = uni;
        averageGrade = grade;
    }

    Student(const Student& other)
    {
        fullName = other.fullName;
        age = other.age;
        university = other.university;
        averageGrade = other.averageGrade;
    }

    void writeToFile()
    {
        m.lock();

        file << "FIO - " << fullName
            << "Age - " << age
            << "University - " << university
            << "Avg - " << averageGrade
            << endl;

        m.unlock();
    }
};

void Logger(Student s)
{
    s.writeToFile();
    Sleep(50);
}

int main()
{
    file.open("students.txt");
    if (!file.is_open())
    {
        cout << "Error\n";
        return 1;
    }

    vector<thread> threads;

    Student s1("Ivanov Ivan", 20, "KPI", 4.5);
    Student s2("Petrov Petr", 21, "KNU", 4.2);
    Student s3("Sidorov Oleg", 19, "NAU", 4.8);

    threads.emplace_back(Logger, s1);
    threads.emplace_back(Logger, s2);
    threads.emplace_back(Logger, s3);

    for (auto& t : threads)
    {
        t.join();
    }

    file.close();
    cout << "All potoks is done\n";
    return 0;
}
