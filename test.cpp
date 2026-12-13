#include <iostream>
#include <string>
using namespace std;

string greet(string name) {
    return "Hello, " + name + "!";
}

int main(){
    string name;
    cout << "Enter your name: ";
    getline(cin, name);
    if (name.empty()) {
        name = "World";
    }
    cout << greet(name) << endl;
    return 0;
} 