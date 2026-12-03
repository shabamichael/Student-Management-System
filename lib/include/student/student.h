#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>


//Student Data model
namespace StudentEntity
{
    
    //Store Student Entity
    struct Student
    {
        private:
            int rollNo;
            std::string fname;
            std::string lname;
            std::string grade;
            double attendance;
    
        public:
            // Default constructor
            Student()=default;

            // Parameterized constructor
            Student(int r, const std::string& fn, const std::string& ln, const std::string& g, double a);
    
            //getters 
            int getRollNo() const;

            std::string getFirstName() const;
            std::string getLastName() const;
            std::string getGrade() const;
            double getAttendance() const;

            //setters
            //void setRollNo(int r) ;
            void setFirstName(const std::string& fn);
            void setLastName(const std::string& ln);
            void setGrade(const std::string& g);
            void setAttendance(double a);
            
    };//struct Student
}//namespace studentEntity

#endif