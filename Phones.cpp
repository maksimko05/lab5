#include <map>
#include <vector>
#include "Phones.h"
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <algorithm>
#define UUID_SYMBOLS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"
#define UUID_SYMBOLS_LENGTH 62

using namespace std;

string generateUUID(){
    string UUID = "";
    for(int i = 0; i < 36; i++){
        UUID += UUID_SYMBOLS[rand() % UUID_SYMBOLS_LENGTH];
    }
    return UUID;
}

OldNokia::OldNokia(int number) : number(number) {
    cout << "  [+] OldNokia created" << endl;
};

void OldNokia::call(const string name) {
    cout << "Calling to " << name << endl;
}

void OldNokia::addContact(const string name, const int number){
    contacts[name] = number;
    contacts.insert({name, number});
}

void OldNokia::removeContact(const string name){
    contacts.erase(name);
}

void OldNokia::showContacts(){
    for (const auto& [name, number] : contacts) {
        cout << "Name: " << name << ", Number: " << number << endl;
    }
}

NewNokia::NewNokia(int number) : OldNokia(number) {
    cout << "  [+] NewNokia created" << endl;
};

void NewNokia::call(const string name){
    cout << "Calling to " << name << " with NewNokia" << endl;
}

void NewNokia::takePhoto() {
    photos.push_back(generateUUID() + ".jpg");
}

void NewNokia::showAllPhotos() {
    for (const auto& photo : photos) {
        cout << "Photo: " << photo << endl;
    }
}

void NewNokia::removePhoto(int index) {
    if (index >= 0 && index < photos.size()) {
        photos.erase(photos.begin() + index);
    } else {
        cout << "Invalid photo index." << endl;
    }
}

Smartphone::Smartphone(int number, vector<string> baseApps) : NewNokia(number), OldNokia(number), apps(baseApps) {
    cout << "  [+] Smartphone created" << endl;
};

void Smartphone::call(const string name){
    cout << "Calling to " << name << " with Smartphone" << endl;
}

void Smartphone::installApp(string name) {
    apps.push_back(name);
}

void Smartphone::showApps() {
    for (const auto& app : apps) {
        cout << "App: " << app << endl;
    }
}

void Smartphone::removeApp(string name) {
    auto it = find(apps.begin(), apps.end(), name);

    if (it != apps.end()) {
        apps.erase(it);
    } else {
        cout << "App not found." << endl;
    }
}

void Smartphone::launchApp(string name) {
    for (const auto& app : apps) {
        if (app == name) {
            cout << "Launching " << name << "..." << endl;
            return;
        }
    }
    cout << "App not found." << endl;
}

Samsung::Samsung(int number, vector<string> baseApps) : NewNokia(number), Smartphone(number, baseApps), OldNokia(number) {
    cout << "  [+] Samsung created" << endl;
}

void Samsung::call(const string name){
    cout << "Calling to " << name << " with Samsung" << endl;
}

void Samsung::takePhoto100xZoom() {
    cout << "Taking photo with 100x zoom..." << endl;
    photos.push_back("super_zoomed_" + generateUUID() + ".jpg");
}

Icloud::Icloud() {};

Iphone::Iphone(int number, vector<string> baseApps) : NewNokia(number), Smartphone(number, baseApps), OldNokia(number) {
    cout << "  [+] Iphone created" << endl;
};

void Iphone::call(const string name){
    cout << "Calling to " << name << " with iPhone" << endl;
}

void Iphone::syncWithIcloud(Icloud icloud) {
    for(const auto& photo : icloud.getPhotos()) {
        auto it = find(this->photos.begin(), this->photos.end(), photo);
        if(it == this->photos.end()) {
            this->photos.push_back(photo);
        }
    }

    for(const auto& photo : this->photos) {
        auto it = find(icloud.getPhotos().begin(), icloud.getPhotos().end(), photo);
        if(it == icloud.getPhotos().end()) {
            icloud.addPhoto(photo);
        }
    }
}

const vector<string>& Icloud::getPhotos() const {
    return photos;
}

void Icloud::addPhoto(string photo) {
    photos.push_back(photo);
}

Xiaomi::Xiaomi(int number, vector<string> baseApps) : NewNokia(number), Smartphone(number, baseApps), OldNokia(number) {
    cout << "  [+] Xiaomi created" << endl;
};

void Xiaomi::call(const string name){
    cout << "Calling to " << name << " with Xiaomi" << endl;
}

void Xiaomi::startConferenceCall(vector<string> contacts) {
    string result = "Starting conference call with: ";
    for (const auto& contact : contacts) {
        auto it = this->contacts.find(contact);
        if(it != this->contacts.end()) {    
            result += contact + " ";
        }
        else{
            cout << contact << " (not in contacts) ";
            return;
        }
    }
    cout << result << endl;
} 

OldNokia::~OldNokia() { cout << "  [~] OldNokia deleted" << endl; }
NewNokia::~NewNokia() { cout << "  [~] NewNokia deleted" << endl; }
Smartphone::~Smartphone() { cout << "  [~] Smartphone deleted" << endl; }
Samsung::~Samsung() { cout << "  [~] Samsung deleted" << endl; }
Iphone::~Iphone() { cout << "  [~] Iphone deleted" << endl; }
Xiaomi::~Xiaomi() { cout << "  [~] Xiaomi deleted" << endl; }
SuperPhone::~SuperPhone() { cout << "  [~] SuperPhone deleted" << endl; }

SuperPhone::SuperPhone(int number, vector<string> baseApps) 
    : OldNokia(number), NewNokia(number), Smartphone(number, baseApps), 
      Samsung(number, baseApps), Iphone(number, baseApps), Xiaomi(number, baseApps) {
    cout << "  [+] SuperPhone created" << endl;
}

void SuperPhone::call(const string name) {
    cout << "Calling to " << name << " with Ultimate SuperPhone" << endl;
}

AlmostSuperPhone::AlmostSuperPhone(int number, vector<string> baseApps)
    : OldNokia(number), NewNokia(number), Smartphone(number, baseApps), 
      Samsung(number, baseApps), Iphone(number, baseApps) {};

void AlmostSuperPhone::call(const string name) {
    cout << "Calling to " << name << " with Almost SuperPhone" << endl;
}

AlmostSuperPhone::~AlmostSuperPhone() {
    cout << "  [~] AlmostSuperPhone deleted" << endl;
}