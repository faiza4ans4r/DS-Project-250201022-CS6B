#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
    ofstream file("citizens.txt");

    string names[10]  = {"Ali", "Sara", "Ahmed", "Ayesha", "Bilal", "Fatima", "Usman", "Maryam", "Hamza", "Hira"};
    string cities[5]  = {"Islamabad", "Lahore", "Karachi", "Rawalpindi", "Multan"};

    for (int i = 1; i <= 100000; i++) {
        string cnic   = "35202" + to_string(1000000 + i);
        string name   = names[i % 10];
        string city   = cities[i % 5];
        int    age    = 20 + (i % 50);
        string gender = (i % 2 == 0) ? "Female" : "Male";

        file << cnic << " " << name << " " << city << " " << age << " " << gender << endl;
    }

    cout << "100000 citizens generated in citizens.txt!" << endl;
    file.close();
    return 0;
}
