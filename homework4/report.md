# 41243215

作業四 Sparse Matrix 稀疏矩陣

## 解題說明

本次作業依照第八題，用課本第 4.9 節的環狀鏈結串列儲存稀疏矩陣，並完成第六題列出的九個函式。程式可以讀寫矩陣、複製、指定、回收節點，也可以做加法、減法、乘法和轉置。

### 資料表示方式

以課本第 217 頁的圖 4.25 為例，這個 $5 \times 4$ 的矩陣有 20 個位置，只有 6 個位置需要資料節點。程式的橫列（row）與直行（column）索引都從 0 開始。

```text
2 0 0 0
4 0 0 3
0 0 0 0
8 0 0 1
0 0 6 0
```

`Triple` 的三個欄位是 `row`、`col`、`value`。以第三個非零項 `(1,3,3)` 為例，前兩個數字是座標，最後的 3 是該位置的值。每個非零項只建立一個節點，橫著走和直著走會經過同一個節點。

| 節點 | 儲存的內容 | 連結方式 |
| --- | --- | --- |
| 總表頭 `H` | `triple` 存列數、行數、非零項數，這裡是 `(5,4,6)` | `right` 指向第一個表頭。沒有表頭時指回自己 |
| 表頭 `H0` 到 `H4` | `head` 為 `true`，使用 `union` 裡的 `next` | `right` 管橫列，`down` 管直行，`next` 連下一個表頭 |
| 資料節點 | `head` 為 `false`，使用 `union` 裡的 `triple` | `right` 連同列下一項，`down` 連同行下一項，尾端各自連回表頭 |

下面用 `a` 到 `f` 標記六個節點。以 `b` 為例，沿 `right` 走到 `c`，沿 `down` 走到 `d`。第 2 列和第 1 行全為 0，所以對應的指標直接指回表頭。

```text
a=(0,0,2)    b=(1,0,4)    c=(1,3,3)
d=(3,0,8)    e=(3,3,1)    f=(4,2,6)

H --right--> H0 --next--> H1 --next--> H2 --next--> H3 --next--> H4 --next--> H

right                     down
H0 → a → H0               H0 → a → b → d → H0
H1 → b → c → H1           H1 → H1
H2 → H2                   H2 → f → H2
H3 → d → e → H3           H3 → c → e → H3
H4 → f → H4               H4 → H4  （未使用）
```

第六題另有一種表示法，所有列共用一條串列，所有行共用另一條串列。用相同的矩陣畫出來如下。`S` 是共用表頭，`D` 另外記錄維度。兩條串列共用同一組資料節點。

```text
D = (5,4)
right   S → a → b → c → d → e → f → S
down    S → a → b → d → f → c → e → S
```

### 解題策略

1. **建立鏈結**。`Matrix(int rows, int cols)` 建立總表頭與 `max(rows, cols)` 個表頭。`Builder` 記住目前橫列的尾端 `last`，也用 `tail[j]` 記住第 $j$ 行的尾端。每加入一項，先接到橫列，再接到直行。兩個方向都立即接回各自的表頭。
2. **輸入和輸出**。`operator>>` 每讀一行就檢查座標、順序和值，再加入暫存矩陣。讀完才交換總表頭，所以中途讀錯時原矩陣不變。`operator<<` 依序走訪每個橫列，印出維度和非零項。
3. **複製與指定**。複製建構子重新建立表頭，再逐項加入新節點。`operator=` 先檢查是否指定給自己，再複製右邊的矩陣並交換總表頭。暫存物件離開函式時，原本的節點就交給解構子回收。
4. **回收和重用**。解構子先回收總表頭，再把每一列接到共用的可用空間串列 `av`。`GetNode()` 優先取用回收的節點，重設內容和指標。串列空了才使用 `new`。程式結束時由 `Cleanup` 逐一 `delete`。
5. **加法和減法**。`Combine()` 同時走訪兩個矩陣的同一列，先處理行索引較小的項。索引相同就一起計算，結果為 0 時略過。減法遇到只有 $B$ 有值的位置，也要將該項變號。
6. **乘法**。對 $C_{ij}$，從 $A$ 的第 $i$ 列沿 `right` 走，從 $B$ 的第 $j$ 行沿 `down` 走。比較 $A$ 的行索引和 $B$ 的列索引，較小的一邊往前移動。相等時把兩個值相乘並累加，兩邊一起前進。
7. **轉置**。按照原矩陣的直行順序走訪，每一行從上往下讀。原本的 `(row, col, value)` 變成 `(col, row, value)`，順序剛好符合新矩陣的橫列順序。

### 輸入與操作方式

第一行輸入 `rows cols`，之後每行一組 `row col value`。列索引非遞減，同一列的行索引嚴格遞增。維度可以是 0，值可正可負，但不能輸入 0、重複座標或超出範圍的座標。

- 一個檔案只能放一個矩陣。讀完指定的項數或遇到結束矩陣的空白行後，`ReadMatrixFile()` 只允許剩下空白字元。最後一筆資料後面也可以直接結束檔案。
- 用鍵盤連續輸入 $A$、$B$ 時，每個矩陣最後多按一次 Enter，用空白行隔開。全零矩陣只要輸入維度再留一個空白行。
- 也可以用課本的 `rows cols terms` 格式，接著輸入剛好 `terms` 筆資料。這種格式不必留空白行。`2 3 0` 就代表一個 $2 \times 3$ 的全零矩陣。

`operator<<` 的第一行只輸出 `rows cols`，後面才是非零項。單一矩陣可以讀到檔案結尾。如果想把兩個矩陣寫進同一個串流，要用 `ss << a << '\n' << b;` 在中間留一個空白行，再用 `ss >> ra >> rb;` 讀回。少了空白行，程式會把第二個矩陣的維度當成下一筆三元組。

| 選項 | 功能 | 尺寸條件 |
| --- | --- | --- |
| `1`、`2` | $A+B$、$A-B$ | 兩邊列數相同，行數也相同 |
| `3` | $A\times B$ | $A$ 的行數等於 $B$ 的列數 |
| `4`、`5` | 分別計算 $A$、$B$ 的轉置 | 任意矩形矩陣 |
| `0` | 結束程式 | 無 |

選單輸入錯誤、運算維度不符或數值超出範圍時，會顯示提示並回到選單。第一次讀取 $A$ 或 $B$ 就失敗時，程式回傳 1。

## 程式實作

| 檔案 | 用途 |
| --- | --- |
| [src/Matrix.h](src/Matrix.h) | 定義 `Triple`、`MatrixNode`、`Matrix`，處理串接、輸入輸出、記憶體管理及運算 |
| [src/main.cpp](src/main.cpp) | 處理鍵盤與檔案輸入、選單、運算結果及計時 |

節點和解構子參考課本 `Fundamentals of Data Structures in C++` 第 219、221、222 頁的 Program 4.29 至 4.31。課本建表時暫用 `next` 記錄行尾。本程式另外用 `tail` 記錄行尾，讓 `next` 從頭到尾都能走訪表頭。即使讀到一半發生錯誤，暫存矩陣的解構子也能按列回收已經接好的節點。

指定運算子會更改左邊的矩陣，所以函式最後沒有加 `const`。右邊的參數使用 `const Matrix&`，並回傳 `Matrix&`，可連續指定。加減法的合併觀念、先複製再交換的做法和選單計時方式沿用作業三。

`MaxInt` 和 `MinInt` 限制節點能儲存的數值，乘法累加時則用 `MaxSum` 和 `MinSum` 檢查範圍。以 `int` 為例，`~0U` 會把無號整數的每個位元都設為 1，右移一位就得到 `int` 的最大值。最小值為 `-MaxInt - 1`。改用 `~0ULL` 右移一位，就能用同樣的方式算出 `long long` 的上下限。

### Matrix.h

```cpp
#ifndef MATRIX_H
#define MATRIX_H

#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct Triple{
    int row, col, value;
};

class Matrix;

class MatrixNode{
    friend class Matrix;
    friend istream& operator>>(istream&, Matrix&);
    friend ostream& operator<<(ostream&, const Matrix&);

private:
    MatrixNode *down, *right;
    bool head;
    union{
        MatrixNode *next;
        Triple triple;
    };

    MatrixNode(bool b, Triple t){
        Reset(b, t);
    }

    void Reset(bool b, Triple t){
        head = b;
        right = down = this;
        if(head)
            next = this;
        else
            triple = t;
    }
};

class Matrix{
    friend istream& operator>>(istream&, Matrix&);
    friend ostream& operator<<(ostream&, const Matrix&);

public:
    Matrix();
    Matrix(const Matrix& a);
    Matrix& operator=(const Matrix& a);
    ~Matrix();

    Matrix operator+(const Matrix& b) const;
    Matrix operator-(const Matrix& b) const;
    Matrix operator*(const Matrix& b) const;
    Matrix Transpose() const;

private:
    static constexpr int MaxInt = ~0U >> 1;
    static constexpr int MinInt = -MaxInt - 1;
    static constexpr long long MaxSum = ~0ULL >> 1;
    static constexpr long long MinSum = -MaxSum - 1;

    MatrixNode *headnode = nullptr;
    inline static MatrixNode *av = nullptr;

    struct Cleanup{
        ~Cleanup(){
            while(av){
                MatrixNode *old = av;
                av = av->right;
                delete old;
            }
        }
    };

    static MatrixNode* GetNode(bool head, Triple t = {}){
        static Cleanup cleanup;
        if(!av)
            return new MatrixNode(head, t);
        MatrixNode *node = av;
        av = av->right;
        node->Reset(head, t);
        return node;
    }

    int Rows() const{ return headnode->triple.row; }
    int Cols() const{ return headnode->triple.col; }

    Matrix(int rows, int cols);
    class Builder;
    Matrix Combine(const Matrix& b, int sign) const;
};

inline Matrix::Matrix(){
    headnode = GetNode(false);
}

inline Matrix::Matrix(int rows, int cols) : Matrix(){
    headnode->triple = {rows, cols, 0};
    MatrixNode *last = nullptr;
    int p = max(rows, cols);
    for(int i = 0; i < p; i++){
        MatrixNode *h = GetNode(true);
        h->next = headnode;
        if(i == 0)
            headnode->right = h;
        else
            last->next = h;
        last = h;
    }
}

class Matrix::Builder{
private:
    MatrixNode *root, *rowHead, *last;
    MatrixNode **tail;
    int currentRow = 0;

public:
    explicit Builder(Matrix& m){
        root = m.headnode;
        rowHead = last = root->right;
        tail = new MatrixNode*[m.Cols()];
        MatrixNode *h = rowHead;
        for(int i = 0; i < m.Cols(); i++){
            tail[i] = h;
            h = h->next;
        }
    }

    Builder(const Builder&) = delete;
    Builder& operator=(const Builder&) = delete;
    ~Builder(){ delete[] tail; }

    void Append(int row, int col, long long value){
        if(value == 0)
            return;
        if(value < MinInt || value > MaxInt || root->triple.value == MaxInt)
            throw "超出 int 範圍";

        while(currentRow < row){
            rowHead = rowHead->next;
            last = rowHead;
            currentRow++;
        }

        MatrixNode *node = GetNode(false, {row, col, static_cast<int>(value)});
        node->right = rowHead;
        last->right = node;
        last = node;

        node->down = tail[col]->down;
        tail[col]->down = node;
        tail[col] = node;
        root->triple.value++;
    }
};

inline Matrix::~Matrix(){
    if(!headnode) return;
    MatrixNode *x = headnode->right;
    headnode->right = av;
    av = headnode;
    while(x != headnode){
        MatrixNode *y = x->right;
        x->right = av;
        av = y;
        x = x->next;
    }
    headnode = nullptr;
}

inline Matrix::Matrix(const Matrix& a) : Matrix(a.Rows(), a.Cols()){
    Builder build(*this);
    const MatrixNode *h = a.headnode->right;
    for(int i = 0; i < a.Rows(); i++){
        for(const MatrixNode *x = h->right; x != h; x = x->right)
            build.Append(i, x->triple.col, x->triple.value);
        h = h->next;
    }
}

inline Matrix& Matrix::operator=(const Matrix& a){
    if(this != &a){
        Matrix temp(a);
        swap(headnode, temp.headnode);
    }
    return *this;
}

inline istream& operator>>(istream& is, Matrix& matrix){
    string line, extra;
    if(!getline(is >> ws, line))
        return is;

    istringstream first(line);
    int rows, cols, count = -1;
    if(!(first >> rows >> cols) || rows < 0 || cols < 0){
        is.setstate(ios::failbit);
        return is;
    }

    first >> ws;
    if(!first.eof() && (!(first >> count) || count < 0 ||
                        count > 1LL * rows * cols || (first >> extra))){
        is.setstate(ios::failbit);
        return is;
    }

    Matrix temp(rows, cols);
    Matrix::Builder build(temp);
    int prevRow = -1, prevCol = -1;
    while(count < 0 || temp.headnode->triple.value < count){
        if(is.eof() || is.peek() == istream::traits_type::eof()){
            if(count >= 0)
                is.setstate(ios::failbit);
            break;
        }
        if(!getline(is, line))
            return is;

        istringstream input(line);
        input >> ws;
        if(input.eof() && count < 0)
            break;

        Triple t;
        if(!(input >> t.row >> t.col >> t.value) || (input >> extra) ||
           t.row < 0 || t.row >= rows || t.col < 0 || t.col >= cols ||
           t.value == 0 || t.row < prevRow ||
           (t.row == prevRow && t.col <= prevCol)){
            is.setstate(ios::failbit);
            return is;
        }
        build.Append(t.row, t.col, t.value);
        prevRow = t.row;
        prevCol = t.col;
    }
    if(is)
        swap(matrix.headnode, temp.headnode);
    return is;
}

inline ostream& operator<<(ostream& os, const Matrix& matrix){
    os << matrix.Rows() << ' ' << matrix.Cols() << '\n';
    const MatrixNode *h = matrix.headnode->right;
    for(int i = 0; i < matrix.Rows(); i++){
        for(const MatrixNode *x = h->right; x != h; x = x->right){
            const Triple& t = x->triple;
            os << t.row << ' ' << t.col << ' ' << t.value << '\n';
        }
        h = h->next;
    }
    return os;
}

inline Matrix Matrix::Combine(const Matrix& b, int sign) const{
    if(Rows() != b.Rows() || Cols() != b.Cols())
        throw "加減法需要相同的列數和行數";

    Matrix result(Rows(), Cols());
    Builder build(result);
    const MatrixNode *ha = headnode->right, *hb = b.headnode->right;
    for(int i = 0; i < Rows(); i++){
        const MatrixNode *x = ha->right, *y = hb->right;
        while(x != ha || y != hb){
            if(y == hb || (x != ha && x->triple.col < y->triple.col)){
                build.Append(i, x->triple.col, x->triple.value);
                x = x->right;
            }
            else if(x == ha || y->triple.col < x->triple.col){
                build.Append(i, y->triple.col, 1LL * sign * y->triple.value);
                y = y->right;
            }
            else{
                long long value = x->triple.value + 1LL * sign * y->triple.value;
                build.Append(i, x->triple.col, value);
                x = x->right;
                y = y->right;
            }
        }
        ha = ha->next;
        hb = hb->next;
    }
    return result;
}

inline Matrix Matrix::operator+(const Matrix& b) const{
    return Combine(b, 1);
}

inline Matrix Matrix::operator-(const Matrix& b) const{
    return Combine(b, -1);
}

inline Matrix Matrix::operator*(const Matrix& b) const{
    if(Cols() != b.Rows())
        throw "乘法需要 A 的行數等於 B 的列數";

    Matrix result(Rows(), b.Cols());
    Builder build(result);
    const MatrixNode *row = headnode->right;
    for(int i = 0; i < Rows(); i++, row = row->next){
        if(row->right == row)
            continue;
        const MatrixNode *col = b.headnode->right;
        for(int j = 0; j < b.Cols(); j++, col = col->next){
            const MatrixNode *x = row->right, *y = col->down;
            long long sum = 0;
            while(x != row && y != col){
                if(x->triple.col < y->triple.row)
                    x = x->right;
                else if(x->triple.col > y->triple.row)
                    y = y->down;
                else{
                    long long product = 1LL * x->triple.value * y->triple.value;
                    if((product > 0 && sum > MaxSum - product) ||
                       (product < 0 && sum < MinSum - product))
                        throw "乘積累加超出 long long 範圍";
                    sum += product;
                    x = x->right;
                    y = y->down;
                }
            }
            build.Append(i, j, sum);
        }
    }
    return result;
}

inline Matrix Matrix::Transpose() const{
    Matrix result(Cols(), Rows());
    Builder build(result);
    const MatrixNode *col = headnode->right;
    for(int j = 0; j < Cols(); j++){
        for(const MatrixNode *x = col->down; x != col; x = x->down)
            build.Append(j, x->triple.row, x->triple.value);
        col = col->next;
    }
    return result;
}

#endif
```

### main.cpp

```cpp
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
```

## 效能分析

設 $A$ 有 $m$ 列、$n$ 行及 $a$ 個非零項，$p=\max(m,n)$。$B$ 有 $b$ 個非零項，乘法時 $B$ 的大小為 $n\times k$。$z$ 表示結果的非零項數，$q$ 是被取代的舊矩陣的表頭數，不含總表頭。$f$ 是程式結束時可用空間串列剩下的節點數。

下表假設矩陣維度為正（$m,n,k\ge 1$），空間計入新結果和暫存陣列，單一數值的讀寫及運算視為固定成本。建立、複製或回收一個 $0\times 0$ 矩陣只需 $O(1)$ 時間。如果用空矩陣取代原有矩陣，仍需 $O(1+q)$ 時間回收舊表頭。只有一個維度為 0 時要另外考慮，例如 $0\times n$ 的矩陣在 $n>0$ 時仍有 $n$ 個表頭。

| 函式或操作 | 時間複雜度 | 額外空間複雜度 | 原因 |
| --- | --- | --- | --- |
| 預設建構、`GetNode()`、`Reset()` | $O(1)$ | $O(1)$ | 只處理一個節點 |
| 建立指定尺寸的矩陣 | $O(p)$ | $O(p)$ | 建立 $p$ 個表頭 |
| `operator>>` | $O(p+a+q)$ | $O(p+a)$ | 依序讀入並串接，成功後回收舊矩陣 |
| `operator<<` | $O(m+a)$ | $O(1)$ | 逐列輸出，只保存走訪指標 |
| 複製建構子 | $O(p+a)$ | $O(p+a)$ | 每個表頭與非零項都有獨立節點 |
| `operator=` | $O(p+a+q)$ | $O(p+a)$ | 複製來源並回收舊內容。自我指定為 $O(1)$ |
| `~Matrix()` | $O(p)$ | $O(1)$ | 每個表頭只處理一次 |
| `operator+`、`operator-` | $O(p+a+b)$ | $O(p+z)$ | 依序合併，$z\leq a+b$ |
| `operator*` | $O(m+k+ka+mb)$ | $O(m+k+z)$ | 比較非空橫列和各直行的索引 |
| `Transpose()` | $O(p+a)$ | $O(p+a)$ | 逐行讀取，依序寫入新的橫列 |
| 程式結束時的 `Cleanup` | $O(f)$ | $O(1)$ | 最後釋放可用串列剩下的 $f$ 個節點 |

### 加減法與乘法分析

加減法每比較一次就至少有一個指標前進。某一邊先走完，另一邊只要把剩下的項處理完，所以走訪的資料節點最多為 $a+b$。建立表頭和跨過空列的時間也要算進去。

計算 $C_{ij}$ 時，如果 $A$ 的第 $i$ 列有 $r_i$ 項，$B$ 的第 $j$ 行有 $c_j$ 項，兩個指標合計最多走過 $r_i+c_j$ 項。$A$ 的每一項最多走訪 $k$ 次，$B$ 的每一項最多走訪 $m$ 次。程式會跳過 $A$ 的空列。每個非空列至少有一項，所以 $A$ 的非空列數最多是 $a$。每個非空列都要檢查 $B$ 的 $k$ 個直行表頭，這部分最多需要 $ka$ 次檢查。加上建立結果表頭的時間，總時間為 $O(m+k+ka+mb)$。當兩個矩陣都很密集時，時間複雜度為 $O(mnk)$。

### 兩種串列表示法的比較

第六題把所有非零項串成兩條共用的串列，一條按列排，另一條按行排。以圖 4.25 為例，沿著 `right` 從節點 `c` 往後走，會從第 1 列直接跳到第 3 列的 `d`。要知道中間少了哪一列，就要看節點的列索引。這次的做法替每一列都保留了表頭。看到 `H2` 的 `right` 指回 `H2`，就知道第 2 列是空的，做乘法時可以直接跳過。

兩種做法各有取捨。共用串列只需要 $O(1+a)$ 的空間，輸出時沿著 `right` 走一圈就好，時間為 $O(1+a)$。本次實作要多存 $p$ 個表頭，空間為 $O(p+a)$，逐列輸出需要 $O(m+a)$。做乘法時，表頭讓我們很容易找到一列或一行的起點和終點。共用串列也能用相同的方法做內積，但得先記下起點，或在走訪時比較座標來判斷何時換列、換行。

如果共用串列也用陣列記住每一行的尾端，讀入或複製需要 $O(n+a)$，轉置後有 $m$ 行，所以建表需要 $O(m+a)$。加減法合併兩條已排序的串列需要 $O(1+a+b)$，連同建立直行連結共需 $O(n+a+b)$。指定時還要回收舊資料，若已記住尾端，就能一次接回可用串列。下方的計時只量測本次實作。

## 測試與驗證

### 測試案例

下表內的 `(r,c,v)` 代表一個非零項。全零矩陣輸出時只保留維度。

| 測試案例 | 操作或輸入 | 預期結果 | 實際結果 |
| --- | --- | --- | --- |
| 加法抵消 | 下方範例選 `1` | 兩個對角位置都抵消 | 只剩 `(0,1,3)`、`(1,0,4)` |
| 減法的右側獨有項 | 下方範例選 `2` | $B$ 的 `(1,0,4)` 變號 | 該位置為 `-4`，共四項 |
| 乘法累加 | 下方範例選 `3` | 左上角是 $2(-2)+3(4)=8$ | 四項依序為 `8,3,-4,-1` |
| 非方陣轉置 | 圖 4.25 的矩陣轉置 | $4 \times 5$，原本空的第 1 行變成空列 | 依序輸出 `(0,0,2) (0,1,4) (0,3,8) (2,4,6) (3,1,3) (3,3,1)` |
| 乘積為零 | `[1,-1]` 乘上直行 `[3,3]` | 兩項抵消 | 只輸出 `1 1` |
| 零維度 | $3 \times 0$ 乘 $0 \times 4$，另測 $0 \times 0$ | 保留結果維度 | 分別只輸出 `3 4`、`0 0` |
| 複製與指定 | 將圖 4.25 複製兩份，原物件改讀 `1 1` 和 `0 0 7` | 副本不跟著改變 | 原物件只剩 7，兩份副本仍有六項 |
| 自我指定 | `a = a` | 內容不變 | 指定前後的輸出完全相同 |
| 無效輸入 | 負維度、越界、零值、重複或逆序、缺欄、項數不足等 | 讀取失敗且不改動舊值 | 24 組皆符合 |
| 尺寸錯誤 | $2 \times 3$ 和 $3 \times 2$ 先加減再相乘 | 拒絕加減，仍可乘 | 提示兩次後算出 `(0,0,5) (1,1,-6)` |
| 檔案與選單 | 找不到輸入檔，另測無效選項後重選 | 檔案錯誤結束，選單可以重試 | 檔案錯誤回傳 1，選單重選成功 |
| 檔案尾端多餘資料 | `1 1 0` 後面多一筆 `0 0 9`，或在結束矩陣的空白行後加上 `bad` | 拒絕讀取 | 兩種情況分別放在第一個或第二個檔案，程式都回傳 1 |
| 檔尾空白 | 最後一筆後面加空格及定位字元，另測最後一行不換行 | 兩種格式都能讀入 | 兩個矩陣都讀取成功，正常顯示選單 |
| 整數範圍 | `2147483647 + 1` 及兩個 $(-2^{31})^2$ 累加 | 停止超出範圍的運算 | 分別偵測到 `int` 和 `long long` 溢位風險 |

我用下方的範例檢查轉置兩次能不能回到原來的矩陣。先選 `4` 得到 $A$ 的轉置，再重新執行程式，$A$ 照原樣輸入，$B$ 改用剛才的轉置結果。選 `5` 後，輸出的三項依序是 `(0,0,2)`、`(0,1,3)`、`(1,1,-1)`，和原本的 $A$ 相同。

我也用下方原本的 $A$ 和 $B$，依序選 `1`、`3`、`1`、`0`。第一次相加只有兩個非零項，相乘後變成四項。再做一次加法，結果只剩 `(0,1,3)` 和 `(1,0,4)`，與第一次相同。這樣可以檢查同一個 `result` 從四項換回兩項時，有沒有留下上一次的資料。

### 編譯與執行指令

在 `homework4/src` 內用 PowerShell 編譯，直接執行即可從鍵盤輸入。

```powershell
g++ -std=c++23 -Wall -Wextra main.cpp -o main.exe
.\main.exe
```

若有兩個矩陣檔案，也可以執行 `.\main.exe A.txt B.txt`，然後從鍵盤選擇運算。上述尺寸錯誤測試的 A 檔為 `2 3`，資料為 `(0,0,2) (0,2,3) (1,1,-1)`。B 檔為 `3 2`，資料為 `(0,0,4) (1,1,6) (2,0,-1)`。存檔時每個三元組各佔一行，數字以空白隔開。

以下是鍵盤模式的範例輸入。兩個矩陣後面各有一個空白行，接著依序選擇五個運算，最後選 0。

```text
2 2
0 0 2
0 1 3
1 1 -1

2 2
0 0 -2
1 0 4
1 1 1

1
2
3
4
5
0
```

以下是將範例輸入導入程式後擷取的完整輸出，使用下方的最佳化編譯設定。每次執行的耗時可能不同。

```text
第一行輸入列數、行數，可再加非零項數。
接著每行輸入 row col value，索引從 0 開始。
未指定項數時，請用空白行結束每個矩陣。
輸入 A
輸入 B
A =
2 2
0 0 2
0 1 3
1 1 -1
B =
2 2
0 0 -2
1 0 4
1 1 1

1. A + B
2. A - B
3. A * B
4. A 轉置
5. B 轉置
0. 退出
輸入： A + B =
2 2
0 1 3
1 0 4
重複執行：2000 次
平均耗時：0.1094 微秒

1. A + B
2. A - B
3. A * B
4. A 轉置
5. B 轉置
0. 退出
輸入： A - B =
2 2
0 0 4
0 1 3
1 0 -4
1 1 -2
重複執行：2000 次
平均耗時：0.1215 微秒

1. A + B
2. A - B
3. A * B
4. A 轉置
5. B 轉置
0. 退出
輸入： A * B =
2 2
0 0 8
0 1 3
1 0 -4
1 1 -1
重複執行：100 次
平均耗時：0.127 微秒

1. A + B
2. A - B
3. A * B
4. A 轉置
5. B 轉置
0. 退出
輸入： A^T =
2 2
0 0 2
1 0 3
1 1 -1
重複執行：2000 次
平均耗時：0.11145 微秒

1. A + B
2. A - B
3. A * B
4. A 轉置
5. B 轉置
0. 退出
輸入： B^T =
2 2
0 0 -2
0 1 4
1 1 1
重複執行：2000 次
平均耗時：0.1117 微秒

1. A + B
2. A - B
3. A * B
4. A 轉置
5. B 轉置
0. 退出
輸入：
```

### 效能量測

量測環境為 Windows 組建 10.0.26300.0、Intel Core i9-12900H、MSYS2 g++ 16.1.0。量測使用以下指令。

```powershell
g++ -std=c++23 -O2 -Wall -Wextra main.cpp -o main.exe
.\main.exe
```

這次沿用作業三的 `chrono::steady_clock`。加法、減法與轉置各重複 2,000 次，乘法重複 100 次。每次完成運算後都檢查經過的時間，若累計已達 250 毫秒就停止重複，改用實際次數計算平均。計時包含運算、結果指定、舊節點回收和時間檢查，輸入和畫面輸出不計入。

每組 $A$、$B$ 都是 $n\times n$，每列各有兩項。$A$ 在第 $i$ 列的第 $i$ 行放 2，在第 $(i+1)\bmod n$ 行放 1。$B$ 的對角線放 −2，在第 $(i+2)\bmod n$ 行放 3。每列按照行索引由小到大輸入。每個尺寸各啟動程式 5 次，依序選 `1, 2, 3, 4, 0`。本次每組都跑完指定次數，表中為五次平均，單位為微秒／次。

| $n$ | 每個矩陣的非零項數 | 加法 | 減法 | 乘法 | $A$ 轉置 |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 10 | 20 | 0.276 | 0.319 | 0.665 | 0.269 |
| 20 | 40 | 0.585 | 0.722 | 2.156 | 0.551 |
| 40 | 80 | 1.139 | 1.315 | 5.869 | 1.075 |
| 80 | 160 | 2.476 | 3.166 | 16.957 | 2.423 |

矩陣邊長從 10 增加到 80，非零項數從 20 增加到 160。這組資料的加法會消掉整條對角線，只留下 $2n$ 項，減法則留下 $3n$ 項。乘法雖然每列只有兩項，仍然會逐一查看 $B$ 的每一行，因此增加得比轉置明顯。這些數值只代表本次輸入及量測環境。

## 申論及開發報告

作業三的多項式只要沿著一個方向走，就能照指數大小合併。這次矩陣還需要直著找資料。我用圖 4.25 的 `(1,0,4)` 來看這件事。從它往右走會遇到同一列的 3，往下走則會遇到同一行的 8。兩條路都從同一個節點出發，所以建立節點時，兩個方向的連結都要處理。

在做乘法時，我覺得最需要注意的是座標。假設 $A$ 的一列是 `[2,0,3]`，$B$ 的一行從上到下是 `[4,6,0]`。兩邊存下來的值分別是 2、3 和 4、6。如果直接把第二個非零項相乘，就會多算 $3\times6$。比較索引後會發現，3 在位置 2，6 在位置 1，只有位置 0 可以相乘，所以這個位置的答案是 8。

原先串接表頭的迴圈寫成 `for(int i; ... )`，沒有給 `i` 初值，讀取它會造成未定義行為。現在建立表頭時就把 `next` 接好，另用行尾陣列處理 `down`，空列、空行也都能從自己的表頭開始和結束。

這次也補上作業三沒有使用的可用空間串列。例如 `H0 → 5 → 8 → H0`，先記住 5，再讓 `H0` 往右接到舊的 `av`，最後把 `av` 移到 5，就得到 `5 → 8 → H0 → 舊 av`。因為每個非零項都已經出現在某一列，再沿直行回收一次就會重複。這也是解構子只需要處理各列的原因。

目前的限制是輸入要先排好，而且回收的節點會保留到再次使用或程式結束。若矩陣曾經很大，之後即使只處理小矩陣，仍會保留之前的記憶體。若矩陣幾乎每個位置都有值，每個節點多出的指標和座標也會增加空間成本。數值使用 32 位元整數，乘法用 64 位元整數累加，中途超出範圍就停止該次運算。
