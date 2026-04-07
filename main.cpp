#include <iostream>
#include "Phones.h"

using namespace std;

int main() {
    cout << "list of constructor of SuperPhone calls: " << endl;
    SuperPhone* monster = new SuperPhone(999999999, {"Matrix"});
    monster->call("Maksimko04");
    
    cout << "\nlist of destructor calls: " << endl;
    delete monster;

    cout << "\nlist of constructor of AlmostSuperPhone calls: " << endl;
    AlmostSuperPhone* almostMonster = new AlmostSuperPhone(999999999, {"Matrix"});
    almostMonster->call("Maksimko04");
    
    cout << "\nlist of destructor calls: " << endl;
    delete almostMonster;
    return 0;
}