#include <iostream>
#include "Phones.h"

using namespace std;

int main() {
    cout << "list of constructor calls: " << endl;
    SuperPhone* monster = new SuperPhone(999999999, {"Matrix"});
    monster->call("Maksimko04");
    
    cout << "\nlist of destructor calls: " << endl;
    delete monster;
    return 0;
}