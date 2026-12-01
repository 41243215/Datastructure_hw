#include <iostream>
#include <limits>
#include <string>
#include "Polynomial.h"

using namespace std;

int main(){
    Polynomial<int> a, b;
    cout << "輸入多項式a的項數，再來輸入係數/指數 ";
    if(!(cin >> a)){
        cerr << "輸入錯誤\n";
        return 1;
    }

    cout << "輸入多項式b的項數，再來輸入係數/指數 ";
    if(!(cin >> b)){
        cerr << "輸入錯誤\n";
        return 1;
    }

    cout << "a = ";
    a.PrintExpression(cout) << '\n';
    cout << "b = ";
    b.PrintExpression(cout) << '\n';

    Polynomial<int> result;
    char operation = '\0';

    while(true){
        cout << "\n1. 相加 (+)\n"
             << "2. 相減 (-)\n"
             << "3. 相乘 (*)\n"
             << "4. 帶入 x\n"
             << "0. 退出\n"
             << "輸入： ";

        string choice;
        if(!(cin >> choice) || choice == "0"){
            break;
        }

        if(choice == "4"){
            cout << "請輸入 x: ";
            float x;
            if(!(cin >> x)){
                if(cin.eof()){
                    break;
                }
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "輸入錯誤。請輸入數字。\n";
                continue;
            }

            cout << "a(" << x << ") = " << a.Evaluate(x) << '\n';
            cout << "b(" << x << ") = " << b.Evaluate(x) << '\n';
            if(operation != '\0'){
                cout << "x = " << x << ": " << result.Evaluate(x) << '\n';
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
            cout << "無效輸入，請輸入 0, 1, 2, 3, 或 4\n";
            continue;
        }

        cout << '(';
        a.PrintExpression(cout) << ") " << operation << " (";
        b.PrintExpression(cout) << ") = ";
        result.PrintExpression(cout) << '\n';
    }
}
