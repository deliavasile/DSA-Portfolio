#include <iostream>
#include <string>
#include "mylist.h"
using namespace std;

class HospitalManagementSystem {
private:
    struct Patient {
        string name;
        string condition;
        Patient() {}
        Patient(string n, string c) {
            name = n;
            condition = c;
        }
    };

    LinkedList<Patient> patients;
    const int beds = 4;

public:
    HospitalManagementSystem() {}

    void admitPatient(string patientName, string condition) {
        Patient newPatient(patientName, condition);
        patients.addLast(newPatient);
    }

    void dischargePatient(int bedIndex) {
        if (bedIndex < 0) {
            cout << "Invalid bed index!" << endl;
            return;
        }

        list_elem<Patient>* current = patients.pfirst; //start at first patient
        int index = 0;

        while (current != NULL) {
            if (index == bedIndex) {
                if (current->prev != NULL)
                    current->prev->next = current->next; //connect prev node to next
                else patients.pfirst = current->next; //if patient is in the first bed

                if (current->next != NULL)
                    current->next->prev = current->prev; //connect next node to prev
                else patients.plast = current->prev; //if patient is in the last bed
                delete current;
                return;
            }
            current = current->next; //next patient
            index++;
        }
        cout << "No patient at " << bedIndex << endl;
    }

    void transferPatient(int sourceBedIndex, int targetBedIndex) {
        if (sourceBedIndex == targetBedIndex) return;

        list_elem<Patient>* current = patients.pfirst; //starts at first patient
        int index = 0;
        Patient toMove; //stores the patient that is moved
        bool found = false;

        while (current != NULL) {
            if (index == sourceBedIndex) {
                toMove = current->info; //make a copy of the pacient info

                if (current->prev != NULL)
                    current->prev->next = current->next;
                else patients.pfirst = current->next; //update first node

                if (current->next != NULL)
                    current->next->prev = current->prev;
                else patients.plast = current->prev; //update last node

                delete current;
                found = true;
                break;
            }
            current = current->next;
            index++;
        }

        if (!found) {
            cout << "Source index not found." << endl;
            return;
        }

        if (sourceBedIndex < targetBedIndex)
            targetBedIndex--; //if source is before target, the list gets smaller

        current = patients.pfirst;
        index = 0;

        if (targetBedIndex < 0) { //add at the beginning
            patients.addFirst(toMove);
            return;
        }

        while (current != NULL) { //insert pacient at targetIndex
            if (index == targetBedIndex) {
                list_elem<Patient>* newNode = new list_elem<Patient>; //new node to insert
                newNode->info = toMove;
                newNode->next = current->next;
                newNode->prev = current;

                if (current->next != NULL)
                    current->next->prev = newNode;
                else patients.plast = newNode; //if last node, update last node

                current->next = newNode;
                return;
            }
            current = current->next;
            index++;
        }
        cout<< "invalid target index" << endl;
        return;
    }

    void displaySystem() {
        list_elem<Patient>* current = patients.pfirst;
        int count = 0, wardNumber = 1;

        cout << "ward " << wardNumber << ": ";
        while (current != NULL) {
            Patient p = current->info;
            cout << p.name << " - " << p.condition;
            count++;
            current = current->next;

            if (count == beds && current != NULL) {
                cout << endl;
                wardNumber++;
                count = 0;
                cout << "ward " << wardNumber << ": ";
            }
        }
        cout << endl;
    }

    string getPatientInfo(int bedIndex) {
        list_elem<Patient>* current = patients.pfirst;
        int index = 0;

        while (current != NULL) {
            if (index == bedIndex) {
                Patient p = current->info;
                return p.name + " - " + p.condition;
            }
            current = current->next;
            index++;
        }
        return "invalid bed index";
    }
};

int main() {
    HospitalManagementSystem test;
    //adding patients
    test.admitPatient("Sergiu", "Pneumonia");
    test.admitPatient("Rares", "Broken Arm");
    test.admitPatient("Andrei", "Flu");
    test.admitPatient("Maria", "Sprained Ankle");
    test.admitPatient("Ioana", "Fever");
    //display all patients
    test.displaySystem();
    //display patients index 0 and 4
    cout << "patient in bed 0: " << test.getPatientInfo(0) << endl;
    cout << "patient in bed 4: " << test.getPatientInfo(4) << endl;
    //discharge patient 0
    test.dischargePatient(0);
    test.displaySystem();
    //transfer patient 1 to 3
    test.transferPatient(1, 3);
    test.displaySystem();
    //edge case-invalid index
    cout << test.getPatientInfo(100) << endl;
    return 0;
}