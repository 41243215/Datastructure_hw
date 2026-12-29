#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include "Matrix.h"

using namespace std;

bool ReadMatrixFile(const char* path, Matrix& matrix){
    ifstream file(path);
    if(!(file >> matrix))
        return false;

    if(!file.eof())
        file >> ws;
    return file.eof() && !file.bad();
}

int main(int argc, char* argv[]){
    constexpr int DefaultRepeats = 2000;
    constexpr int MultiplyRepeats = 100;
    constexpr auto TimeLimit = chrono::milliseconds(250);
    Matrix a, b, result;

    if(argc == 3){
        if(!ReadMatrixFile(argv[1], a) || !ReadMatrixFile(argv[2], b)){
            cerr << "矩陣檔案開啟或輸入錯誤\n";
            return 1;
        }
    }
    else if(argc == 1){
        cout << "第一行輸入列數、行數，可再加非零項數。\n"
             << "接著每行輸入 row col value，索引從 0 開始。\n"
             << "未指定項數時，請用空白行結束每個矩陣。\n";
        cout << "輸入 A\n";
        if(!(cin >> a)){
            cerr << "A 輸入錯誤\n";
            return 1;
        }
        cout << "輸入 B\n";
        if(!(cin >> b)){
            cerr << "B 輸入錯誤\n";
            return 1;
        }
    }
    else{
        cerr << "用法：main.exe 或 main.exe A.txt B.txt\n";
        return 1;
    }

    cout << "A =\n" << a << "B =\n" << b;

    while(true){
        cout << "\n1. A + B\n2. A - B\n3. A * B\n"
             << "4. A 轉置\n5. B 轉置\n0. 退出\n輸入： ";
        string choice;
        if(!(cin >> choice) || choice == "0")
            break;
        if(choice.size() != 1 || choice[0] < '1' || choice[0] > '5'){
            cout << "請輸入 0 到 5\n";
            continue;
        }

        string labels[] = {"A + B", "A - B", "A * B", "A^T", "B^T"};
        int op = choice[0] - '0';
        int repeat = (op == 3) ? MultiplyRepeats : DefaultRepeats;
        try{
            auto start = chrono::steady_clock::now();
            for(int i = 0; i < repeat; i++){
                if(op == 1)
                    result = a + b;
                else if(op == 2)
                    result = a - b;
                else if(op == 3)
                    result = a * b;
                else if(op == 4)
                    result = a.Transpose();
                else
                    result = b.Transpose();

                if(chrono::steady_clock::now() - start >= TimeLimit){
                    repeat = i + 1;
                    break;
                }
            }
            auto end = chrono::steady_clock::now();
            chrono::duration<double, micro> elapsed = end - start;

            cout << labels[op - 1] << " =\n" << result;
            cout << "重複執行：" << repeat << " 次\n";
            cout << "平均耗時：" << elapsed.count() / repeat << " 微秒\n";
        }
        catch(const char* message){
            cout << message << '\n';
        }
    }
    return 0;
}
