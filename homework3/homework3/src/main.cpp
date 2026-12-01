#include <iostream>
#include <limits>
#include <string>
#include "Polynomial.h"

using namespace std;

int main(){
    Polynomial<int> a, b;
    cout << "Enter a (number of terms, then coefficient and exponent pairs): ";
    if(!(cin >> a)){
        cerr << "Invalid input for a.\n";
        return 1;
    }

    cout << "Enter b (same format): ";
    if(!(cin >> b)){
        cerr << "Invalid input for b.\n";
        return 1;
    }

    cout << "a = ";
    a.PrintExpression(cout) << '\n';
    cout << "b = ";
    b.PrintExpression(cout) << '\n';

    Polynomial<int> result;
    char operation = '\0';

    while(true){
        cout << "\n1. Add (+)\n"
             << "2. Subtract (-)\n"
             << "3. Multiply (*)\n"
             << "4. Evaluate at x\n"
             << "0. Exit\n"
             << "Choice: ";

        string choice;
        if(!(cin >> choice) || choice == "0"){
            break;
        }

        if(choice == "4"){
            cout << "Enter x: ";
            float x;
            if(!(cin >> x)){
                if(cin.eof()){
                    break;
                }
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid x. Enter a number.\n";
                continue;
            }

            cout << "a(" << x << ") = " << a.Evaluate(x) << '\n';
            cout << "b(" << x << ") = " << b.Evaluate(x) << '\n';
            if(operation != '\0'){
                cout << "Last result at x = " << x << ": " << result.Evaluate(x) << '\n';
            }
            continue;
        }

        if(choice == "1"){
            result = a + b;
            operation = '+';
        }
        else if(choice == "2"){
            result = a - b;
            operation = '-';
        }
        else if(choice == "3"){
            result = a * b;
            operation = '*';
        }
        else{
            cout << "Invalid choice. Enter 0, 1, 2, 3, or 4.\n";
            continue;
        }

        cout << '(';
        a.PrintExpression(cout) << ") " << operation << " (";
        b.PrintExpression(cout) << ") = ";
        result.PrintExpression(cout) << '\n';
    }
}
