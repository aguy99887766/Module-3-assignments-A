#include <iostream>
#include <utility>
#include <string>
#include <sstream>
#include <limits>

template <typename T>
class array {

private:
    T userArray[16];

public:

    array() {
        for (int i = 0; i < 16; i++){ 
            userArray[i] = T();
        }
    }

    void setValue(T value, int index) {
        userArray[index] = value;
    }

    T getValue(int index) const {
        if (index >= 0 && index < 16) { 
            return userArray[index];
        }
        return T();
    }

};

class studentData {
private:
    std::string grade;
    array<int> grades;
public:
    void setGrade(int value) {
        /*
            Value: INT - Set the number for the list
            
            this is for the list and adds the value to the list
        */
        try {
            for (int i = 0; i < 16; i++) {
                if (grades.getValue(i) == 0) {
                    grades.setValue(value, i);
                    return;
                }
            }

            throw std::string("Error: All values are filled!");
        } catch (const std::string& e) {
            std::cout << e << std::endl;
        }
    }

    std::pair<int, int> returnLargest() const {
        /*
        
            Returns the largest value out of the list
        
        */


        int maxNum = grades.getValue(0);
        int moduleNum = 0;
        int value;

        for (int i = 1; i < 16; i++) {
            value = grades.getValue(i);
            if (value > maxNum) {
                maxNum = value;
                moduleNum = i+1;
            }


        }

        return std::make_pair(moduleNum, maxNum);
    }

    std::pair<int, int> returnLowest() const {
        /*
       
        Does the same thing as returnLargest but in reverse, takes the lowest number
        
        */

        int minNum = grades.getValue(0);
        int moduleNum = 0;
        int value;

        for (int i = 1; i < 16; i++) {
            value = grades.getValue(i);
            if (value < minNum) {
                minNum = value;
                moduleNum = i+1;
            }
        }


        return std::make_pair(moduleNum, minNum);

    }

    double takeAverage() {
        /*
      
        cycles through all the values in the list then divides by 16
        
        */
        double total = 0;
        
        for (int i = 0; i < 16; i++) {
            total += grades.getValue(i);
        }

        return total / 16.0;

    }


};


template <typename T>
void input(const std::string& question, T& value) {
    /*
    
    user input, has validation check
    
    */
    while (true) {
        std::cout << question << ": ";
        std::cin >> value; 

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Validation failed. Try again." << std::endl;
            
        } else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        

    }
}




int main() {
    /*
    
    Main function that executes all the functions/commands I created.
    
    */
    studentData student;
    int userValue;

    for (int i = 0; i < 16; i++) {
        std::string question = "What is the grade for module " + std::to_string(i+1);
        input(question, userValue);
        student.setGrade(userValue);
    }

    std::pair highestVal = student.returnLargest();
    std::pair lowestVal = student.returnLowest();

 
    std::cout << "Your lowest score was in module " << lowestVal.first
            << " with " << lowestVal.second << std::endl;
 
    std::cout << "Your highest score was in module " << highestVal.first
            << " with " << highestVal.second << std::endl;
   
        


    std::cout << "Average Grade: " << student.takeAverage() << std::endl;

    return 0;
}