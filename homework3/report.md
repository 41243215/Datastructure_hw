# 41243215

作業三 Circular Linked List Polynomial

## 解題說明

本次作業先實作一般鏈結串列和迭代器，再用有表頭節點的環狀鏈結串列儲存多項式。多項式使用整數係數，可以輸入、輸出、複製、相加、相減、相乘，也可以代入數值求值。

### 資料表示方式

- `Term<T>` 有兩個欄位。`coef` 是係數，`exp` 是指數。主程式使用 `Polynomial<int>`，所以裡面每一項都是 `Term<int>`。
- `ChainNode<T>` 的 `data` 儲存資料，`link` 指向下一個節點。用在多項式時，`data` 就是一整個 `Term<int>`。
- `Chain<T>` 用 `first` 記住第一個節點。空串列的 `first` 是 `nullptr`，最後一個節點的 `link` 也接到 `nullptr`。`Begin()` 和 `End()` 分別回傳起點和結束位置。
- `ChainIterator<T>` 用 `current` 記住目前節點。`*it` 取出資料，`it->coef` 可以讀取資料裡的欄位，`++it` 則沿著 `link` 移到下一個節點。`ConstChainIterator<T>` 提供唯讀走訪，像 `Evaluate()` 讀取多項式時就使用它。
- `CircularListWithHeader<T>` 用 `head` 指向表頭，`last` 指向尾端。多項式的 `poly` 就是這種串列。`begin()` 從 `head->link` 開始，`end()` 代表表頭的位置。零多項式只有表頭，這時 `head->link` 和 `last` 都指向 `head`。

例如 $3x^4-2x$ 會存成下面的環狀串列。

| 節點 | `coef` | `exp` | 代表的項 | `link` 指向 |
| --- | ---: | ---: | --- | --- |
| 表頭 `head` | - | - | 不計入多項式 | 第一項 |
| 第一項 | 3 | 4 | $3x^4$ | 第二項 |
| 第二項，也是 `last` | -2 | 1 | $-2x$ | 表頭 |

### 解題策略

1. **新增項目 `InsertBack()`**。建立新節點時，先讓它的 `link` 指回表頭，再讓舊的 `last` 接到新節點。最後更新 `last`。空串列的 `last` 一開始就是表頭，所以插入第一項也能用相同的步驟。
2. **複製建構子與 `operator=`**。複製時先建立自己的表頭，再用 `InsertBack()` 依序複製來源串列的每一項。指定時先做一份副本，再交換表頭和尾端。暫存物件離開函式時會清掉左邊原有的節點。若把物件指定給自己，就直接回傳。`Polynomial` 的預設複製與指定會呼叫成員 `poly` 對應的函式。
3. **解構子**。環狀串列從表頭後面逐一刪除節點。每次先記住要刪的節點，讓表頭接到下一個，再使用 `delete`。剩下表頭時才把表頭釋放。一般 `Chain` 則從 `first` 開始，走到 `nullptr` 為止。
4. **加法 `operator+`**。用 `ai` 和 `bi` 分別走訪兩邊。指數相同就把係數相加，結果為 0 時省略該項。指數不同就先存指數較大的那一項，只移動那一邊。某一邊走完後，再把另一邊剩下的項接上去。
5. **減法 `operator-`**。走訪方法和加法相同。同指數就用左邊係數減右邊係數。只出現在左邊的項照原樣存入，只出現在右邊的項要將係數變號。最後接上右邊剩餘項時也要變號。
6. **乘法 `operator*`**。左邊每一項都乘上右邊每一項，係數相乘、指數相加。把這一輪的乘積先放進 `temp`，再用 `c = c + temp` 和累積結果合併。相同指數的乘積會在加法裡合併。
7. **代入求值 `Evaluate()`**。逐項算出係數乘上 $x$ 的指數次方，再累加到 `result`。例如 $3x^4-2x$ 代入 $x=2$，得到 $48-4=44$。
8. **輸入 `operator>>`**。先讀項數，再讀各項的係數和指數。通過檢查的項先接到暫存多項式，全部讀完才指定給原物件。讀到一半失敗時，原物件會保留原本的資料。
9. **輸出 `operator<<` 與 `PrintExpression()`**。`operator<<` 先數項數，再依序印出係數和指數，輸出格式可以直接交回 `operator>>` 讀取。`PrintExpression()` 給主程式的選單使用，會處理第一項的正負號、項與項之間的符號，以及 `x` 和次方。例如同一個多項式可以分別輸出 `2 3 4 -2 1` 和 `3x^4 - 2x`。

### 輸入與操作方式

輸入格式是 `n c1 e1 c2 e2 ... cn en`。`n` 是項數，每對數字先寫係數，再寫指數。數字以空白或換行隔開。例如 `2 3 4 -2 1` 代表 $3x^4-2x$。每個多項式可以各用一行輸入。

- 項數為 0 時代表零多項式，後面不用輸入係數或指數。
- 項數不可為負數。係數為非零整數，可以是負數。
- 指數是非負整數，必須由大到小排列，不能重複。
- 主程式先讀 `a` 和 `b`，再顯示兩個多項式和選單。若讀取 `a` 或 `b` 失敗，會印出錯誤訊息並結束。

| 選項 | 功能 |
| --- | --- |
| `1` | 顯示 `a + b` 的完整算式 |
| `2` | 顯示 `a - b` 的完整算式 |
| `3` | 顯示 `a * b` 的完整算式 |
| `4` | 讀入 `x`，顯示 `a`、`b` 的值。已有運算結果時，也會對最近一次的結果求值 |
| `0` | 結束程式 |

每做完一次操作就回到選單。選項無效或求值時輸入非數字，程式會提示再試一次。

選擇加、減或乘時，程式會在算式後顯示重複執行的次數和平均耗時。

## 程式實作

| 檔案 | 用途 |
| --- | --- |
| `src/Chain.h` | 實作節點、一般串列、一般迭代器和唯讀迭代器 |
| `src/CircularListWithHeader.h` | 實作環狀串列、尾端插入、深拷貝、指定與釋放節點 |
| `src/Polynomial.h` | 定義 `Term`、`Polynomial`、運算與兩種輸出方式 |
| `src/main.cpp` | 讀取兩個多項式，處理選單、結果顯示與效能計時 |

`ChainNode` 用 `friend` 讓串列和迭代器能存取私有的 `data` 和 `link`。多項式的輸入、輸出運算子也宣告為 `friend`，才能使用成員 `poly`。用迭代器走訪時，只要移到下一個節點，就能依序讀取每一項。

表頭提供固定的起點和結束位置，讓空串列和非空串列可以用同一種走訪條件。複製時，每個串列重新建立自己的節點，這就是深拷貝。兩個串列可以分開修改和釋放。

### Chain.h

```cpp
#ifndef CHAIN_H
#define CHAIN_H
#include <algorithm>

using namespace std;

template <class T> class Chain;
template <class T> class ChainIterator;
template <class T> class ConstChainIterator;
template <class T> class CircularListWithHeader;

template <class T>
class ChainNode{
    friend class Chain<T>;
    friend class ChainIterator<T>;
    friend class ConstChainIterator<T>;
    friend class CircularListWithHeader<T>;

private:
    T data;
    ChainNode<T>* link;

    ChainNode(const T& e, ChainNode<T>* next)
        : data(e), link(next){}
};

template <class T>
class ChainIterator{
public:
    ChainIterator(ChainNode<T>* startNode = nullptr){
        current = startNode;
    }

    T& operator*() const{
        return current->data;
    }

    T* operator->() const{
        return &current->data;
    }

    ChainIterator& operator++(){
        current = current->link;
        return *this;
    }

    ChainIterator operator++(int){
        ChainIterator old = *this;
        current = current->link;
        return old;
    }

    bool operator==(const ChainIterator& right) const{
        return current == right.current;
    }

    bool operator!=(const ChainIterator& right) const{
        return !(*this == right);
    }


private:
    ChainNode<T>* current;
};



template <class T>
class ConstChainIterator{
public:
    ConstChainIterator(const ChainNode<T>* startNode = nullptr){
        current = startNode;
    }

    const T& operator*() const{
        return current->data;
    }

    const T* operator->() const{
        return &current->data;
    }

    ConstChainIterator& operator++(){
        current = current->link;
        return *this;
    }

    ConstChainIterator operator++(int){
        ConstChainIterator old = *this;
        current = current->link;
        return old;
    }

    bool operator==(const ConstChainIterator& right) const{
        return current == right.current;
    }

    bool operator!=(const ConstChainIterator& right) const{
        return !(*this == right);
    }


private:
    const ChainNode<T>* current;
};

template <class T>
class Chain{
public:
    using iterator = ChainIterator<T>;

    iterator Begin(){
        return iterator(first);
    }

    iterator End(){
        return iterator(nullptr);
    }

    Chain(){
        first = nullptr;
    }

    void InsertFront(const T& e){
        first = new ChainNode<T>(e, first);
    }

    Chain(const Chain& other) : Chain(){
        const ChainNode<T>* current = other.first;
        ChainNode<T>* last = nullptr;

        while(current != nullptr){
            ChainNode<T>* newNode = new ChainNode<T>(current->data, nullptr);

            if(last == nullptr){
                first = newNode;
            }
            else{
                last->link = newNode;
            }

            last = newNode;
            current = current->link;
        }
    }

    Chain& operator=(const Chain& other){
        if(this != &other){
            Chain temp(other);
            swap(first, temp.first);
        }
        return *this;
    }

    ~Chain(){
        while(first != nullptr){
            ChainNode<T>* current = first;
            first = first->link;
            delete current;
        }
    }

private:
    ChainNode<T>* first;
};

#endif
```

### CircularListWithHeader.h

```cpp
#ifndef CIRCULAR_LIST_WITH_HEADER_H
#define CIRCULAR_LIST_WITH_HEADER_H

#include "Chain.h"
#include <algorithm>

using namespace std;

template <class T>
class CircularListWithHeader{
public:
    using Iterator = ChainIterator<T>;

    Iterator begin(){
        return Iterator(head->link);
    }

    Iterator end(){
        return Iterator(head);
    }

    using ConstIterator = ConstChainIterator<T>;

    ConstIterator begin() const{
        return ConstIterator(head->link);
    }

    ConstIterator end() const{
        return ConstIterator(head);
    }
    
    CircularListWithHeader(){
        head = new ChainNode<T>(T{}, nullptr);
        head->link = head;
        last = head;
    }

    CircularListWithHeader(const CircularListWithHeader& other)
        : CircularListWithHeader(){
        const ChainNode<T>* current = other.head->link;

        while(current != other.head){
            InsertBack(current->data);
            current = current->link;
        }
    }

    CircularListWithHeader& operator=(const CircularListWithHeader& other){
        if(this != &other){
            CircularListWithHeader temp(other);
            swap(head, temp.head);
            swap(last, temp.last);
        }
        return *this;
    }

    void InsertBack(const T& e){
        ChainNode<T>* newNode = new ChainNode<T>(e, head);
        last->link = newNode;
        last = newNode;
    }

    ~CircularListWithHeader(){
        while(head->link != head){
            ChainNode<T>* current = head->link;
            head->link = current->link;
            delete current;
        }
        delete head;
    }

private:
    ChainNode<T>* head;
    ChainNode<T>* last;
};

#endif
```

### Polynomial.h

```cpp
#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include "CircularListWithHeader.h"
#include <iostream>
#include <cmath>

using namespace std;

template <class T>
struct Term{
    T coef;
    int exp;
};

template <class T>
class Polynomial{
public:
    Polynomial() = default;
    Polynomial& operator=(const Polynomial& p) = default;
    ~Polynomial() = default;
    Polynomial(const Polynomial& a) = default;

    friend istream& operator>>(istream& is, Polynomial& x){
        int n;
        if(!(is >> n)){
            return is;
        }
        if(n < 0){
            is.setstate(ios::failbit);
            return is;
        }

        Polynomial temp;
        int previousExponet = 0;

        for(int i = 0; i < n; i++){
            T c;
            int e;
            if(!(is >> c >> e)){
                return is;
            }
            if(c == 0 || e < 0 || (i > 0 && e >= previousExponet)){
                is.setstate(ios::failbit);
                return is;
            }

            temp.poly.InsertBack(Term<T>{c, e});
            previousExponet = e;
        }

        x = temp;
        return is;
    }

    friend ostream& operator<<(ostream& os, Polynomial& x){
        int n = 0;
        for(auto ai = x.poly.begin(); ai != x.poly.end(); ai++){
            n++;
        }

        os << n;
        for(auto ai = x.poly.begin(); ai != x.poly.end(); ai++){
            os << ' ' << ai->coef << ' ' << ai->exp;
        }

        return os;
    }

    ostream& PrintExpression(ostream& os) const{
        auto ai = poly.begin();
        if(ai == poly.end()){
            os << 0;
            return os;
        }

        bool first = true;
        for(; ai != poly.end(); ++ai){
            T coefficient = ai->coef;
            int exponent = ai->exp;

            if(first){
                if(coefficient < 0){
                    os << "-";
                }
            }
            else{
                if(coefficient > 0){
                    os << " + ";
                }
                else{
                    os << " - ";
                }
            }

            if(coefficient < 0){
                coefficient = -coefficient;
            }
            if(exponent == 0 || coefficient != 1){
                os << coefficient;
            }
            if(exponent > 0){
                os << "x";
                if(exponent > 1){
                    os << "^" << exponent;
                }
            }

            first = false;
        }
        return os;
    }

    float Evaluate(float x) const{
        float result = 0;

        for(auto ai = poly.begin(); ai != poly.end(); ai++){
            result += ai->coef * pow(x, ai->exp);
        }

        return result;
    }

    Polynomial operator+(const Polynomial& b) const{
        Polynomial c;
        auto ai = poly.begin();
        auto bi = b.poly.begin();
        const auto aEnd = poly.end();
        const auto bEnd = b.poly.end();

        while (ai != aEnd && bi != bEnd){
            if(ai->exp == bi ->exp){
                T sum = ai->coef + bi->coef;
                if(sum != 0){
                    c.poly.InsertBack(Term<T>{sum, ai->exp});
                }
                ai++;
                bi++;
            }
            else if(ai->exp < bi->exp){
                c.poly.InsertBack(*bi);
                bi++;
            }
            else{
                c.poly.InsertBack(*ai);
                ai++;
            }
        }
        
        for(; ai != aEnd; ai++){
            c.poly.InsertBack(*ai);
        }
        for(; bi != bEnd; bi++){
            c.poly.InsertBack(*bi);
        }

        return c;
    }

    Polynomial operator-(const Polynomial& b) const{
        Polynomial c;
        auto ai = poly.begin();
        auto bi = b.poly.begin();
        const auto aEnd = poly.end();
        const auto bEnd = b.poly.end();

        while (ai != aEnd && bi != bEnd){
            if(ai->exp == bi ->exp){
                T difference = ai->coef - bi->coef;
                if(difference != 0){
                    c.poly.InsertBack(Term<T>{difference, ai->exp});
                }
                ai++;
                bi++;
            }
            else if(ai->exp < bi->exp){
                c.poly.InsertBack(Term<T>{-bi->coef, bi->exp});
                bi++;
            }
            else{
                c.poly.InsertBack(*ai);
                ai++;
            }
        }
        
        for(; ai != aEnd; ai++){
            c.poly.InsertBack(*ai);
        }
        for(; bi != bEnd; bi++){
            c.poly.InsertBack(Term<T>{-bi->coef, bi->exp});
        }

        return c;
    }

    Polynomial operator*(const Polynomial& b) const{
        Polynomial c;

        for(auto ai = poly.begin(); ai != poly.end(); ai++){
            Polynomial temp;

            for(auto bi = b.poly.begin(); bi != b.poly.end(); bi++){
                T coefficient = ai->coef * bi->coef;
                int exponent = ai->exp + bi->exp;

                if(coefficient != 0){
                    temp.poly.InsertBack(Term<T>{coefficient, exponent});
                }
            }

            c = c + temp;
        }

        return c;
    }

private:
    CircularListWithHeader<Term<T>> poly;
};

#endif
```

### main.cpp

```cpp
#include <iostream>
#include <string>
#include <chrono>
#include "Polynomial.h"

using namespace std;

int main(){
    Polynomial<int> a, b;
    cout << "輸入多項式a的項數，再來輸入係數/指數： ";
    if(!(cin >> a)){
        cerr << "輸入錯誤\n";
        return 1;
    }

    cout << "輸入多項式b的項數，再來輸入係數/指數： ";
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
                string invalidInput;
                getline(cin, invalidInput);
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

        int repeat = 2000;
        if(choice == "1"){
            operation = '+';
        }
        else if(choice == "2"){
            operation = '-';
        }
        else if(choice == "3"){
            operation = '*';
            repeat = 100;
        }
        else{
            cout << "無效輸入，請輸入 0, 1, 2, 3, 或 4\n";
            continue;
        }

        auto start = chrono::steady_clock::now();
        if(operation == '+'){
            for(int i = 0; i < repeat; i++){
                result = a + b;
            }
        }
        else if(operation == '-'){
            for(int i = 0; i < repeat; i++){
                result = a - b;
            }
        }
        else{
            for(int i = 0; i < repeat; i++){
                result = a * b;
            }
        }
        auto end = chrono::steady_clock::now();

        chrono::duration<double, micro> elapsed = end - start;
        double average = elapsed.count() / repeat;

        cout << '(';
        a.PrintExpression(cout) << ") " << operation << " (";
        b.PrintExpression(cout) << ") = ";
        result.PrintExpression(cout) << '\n';
        cout << "重複執行：" << repeat << " 次\n";
        cout << "平均耗時：" << average << " 微秒\n";
    }
}
```

## 效能分析

設左邊多項式有 $m$ 項，右邊有 $n$ 項，單一多項式或串列有 $t$ 個資料節點。遇到輸入或指定要取代既有內容時，用 $s$ 表示原本的項數。表中的額外空間包含這次新建立的節點。以下以固定型別的單次數值運算和每項輸入輸出為常數成本，省略建立表頭等固定成本。

| 函式或操作 | 時間複雜度 | 額外空間複雜度 | 原因 |
| --- | --- | --- | --- |
| `ChainNode` 建構、`Chain` 建構、環狀串列建構、`Polynomial` 預設建構 | $O(1)$ | $O(1)$ | 初始化成員或配置一個表頭節點 |
| `Begin()`、`End()`、`begin()`、`end()`，兩種迭代器的建構、存取、遞增和比較 | $O(1)$ | $O(1)$ | 讀取、複製或比較單一指標 |
| `InsertFront()`、`InsertBack()` | $O(1)$ | $O(1)$ | 已經有起點或尾端指標，只需建立一個節點並調整連結 |
| 複製建構子 | $O(t)$ | $O(t)$ | 每個資料節點複製一次 |
| `operator=` | $O(t+s)$ | $O(t)$ | 複製右邊的 $t$ 項，交換指標後清理左邊原有的 $s$ 項。自我指定是 $O(1)$ |
| 解構子 | $O(t)$ | $O(1)$ | 逐一釋放節點，環狀串列最後多釋放表頭 |
| `operator>>` | $O(t+s)$ | $O(t)$ | 成功時讀入 $t$ 項並經過一次指定，原有 $s$ 項會被釋放 |
| `operator<<` | $O(t)$ | $O(1)$ | 走訪兩次，一次數項數，一次輸出 |
| `PrintExpression()` | $O(t)$ | $O(1)$ | 走訪一次，每項直接寫出 |
| `Evaluate()` | $O(t)$ | $O(1)$ | 逐項呼叫 `pow()` 並累加 |
| `operator+`、`operator-` | $O(m+n)$ | $O(m+n)$ | 合併兩邊的項，空間主要用於結果串列 |
| `operator*`，$m,n\ge 1$ | $O(m^2n)$ | $O(mn)$ | 反覆產生一輪乘積，再和累積結果合併 |

### 加減法分析

兩邊的指數已經遞減排列。每次比較後至少有一個迭代器前進，指數相同時兩邊一起前進。最後追加剩餘項時，每個節點也只處理一次。因此總時間為 $O(m+n)$，結果最多 $m+n$ 項。若只算走訪和計算用的區域變數，額外空間為 $O(1)$。

### 乘法分析

外層走左邊的 $m$ 項，內層每次走右邊的 $n$ 項，所以建立所有乘積原本需要 $O(mn)$。不過每一輪完成後，還會執行 `c = c + temp`。

第 $k$ 輪開始前，`c` 最多有 $(k-1)n$ 項，這一輪的 `temp` 最多有 $n$ 項。這次加法要合併最多 $kn$ 項，後續指定和清理也在 $O(kn)$ 以內。把從第 1 輪到第 $m$ 輪的時間加起來，得到 $O(n(1+2+\cdots+m))=O(m^2n)$。如果很多指數相同或抵消，`c` 的項數會比較少。某一邊是零多項式時，結果為零。右邊是零時，目前程式仍會走完左邊的 $m$ 項。

乘法過程中會同時存在累積結果、單輪乘積和合併時的副本。即使同時保留數份串列，最大量級仍是 $O(mn)$。

## 測試與驗證

### 測試案例

| 測試案例 | 操作或輸入 | 預期結果 | 實際結果 |
| --- | --- | --- | --- |
| 加減乘與求值 | `2 1 1 1 0`、`2 1 1 -1 0`，選 `1`、`2`、`3`、`4`，代入 `2` | 和為 `2x`，差為 `2`，積為 `x^2 - 1`，積代入後為 `3` | 印出 `2x`、`2`、`x^2 - 1` 和 `x = 2: 3` |
| 零多項式 | `0`、`0`，選 `1`、`2`、`3`、`4`，代入 `-1` | 加減乘及求值都為 `0` | 加減乘都印出 `0`，運算結果印出 `x = -1: 0` |
| 右邊獨有項的減法 | `2 3 4 2 2`、`3 3 4 -1 3 5 0`，選 `2` | 右邊獨有項變號，結果為 `x^3 + 2x^2 - 5` | 印出 `x^3 + 2x^2 - 5` |
| 乘法合併同類項 | `2 2 1 3 0`、`2 1 1 1 0`，選 `3` | $(2x+3)(x+1)$ 得到 `2x^2 + 5x + 3` | 印出 `2x^2 + 5x + 3` |
| 代入小數 | 接上一例選 `4`，代入 `-0.5` | `a` 為 `2`，`b` 為 `0.5`，乘積為 `1` | 印出 `a(-0.5) = 2`、`b(-0.5) = 0.5`、`x = -0.5: 1` |
| 同指數全部抵消 | `2 2 2 -3 0`、`2 -2 2 3 0`，選 `1` | 所有項都抵消，結果為 `0` | 印出 `(2x^2 - 3) + (-2x^2 + 3) = 0` |
| 複製獨立性 | 將 `2 3 4 -2 1` 分別用複製建構子和指定運算子複製，再把原多項式讀成 `1 7 0` | 原物件更新，兩份副本都保留原資料 | 原物件為 `1 7 0`，兩份副本都為 `2 3 4 -2 1` |
| `Chain<int>::iterator` | 空串列先比對 `Begin()`、`End()`，接著依序在前端插入 `1` 和 `2` | 空串列起點等於終點，插入後先讀到 `2`、再讀到 `1` | 空串列比較通過，迭代順序為 `2 1`，最後等於 `End()` |
| 唯讀迭代器 | 環狀串列依序插入 `7`、`9`，透過 `const` 參照走訪 | 讀到 `7 9`，之後到表頭 | 讀到 `7 9`，最後等於 `end()` |
| `operator<<` 外部格式 | 輸出 $3x^4-2x$ 和零多項式 | 分別印出 `2 3 4 -2 1` 與 `0` | 分別印出 `2 3 4 -2 1` 與 `0` |
| 輸入失敗保留原資料 | 對原本是 `1 7 0` 的物件讀入 `2 9 1 8 2` | 輸入失敗，原物件仍為 `1 7 0` | 確認輸入失敗，原資料仍輸出 `1 7 0` |
| 項數為負 | `-1` | 顯示輸入錯誤，結束狀態為 `1` | 顯示「輸入錯誤」，結束狀態為 `1` |
| 係數為零 | `1 0 2` | 顯示輸入錯誤，結束狀態為 `1` | 顯示「輸入錯誤」，結束狀態為 `1` |
| 指數為負 | `1 2 -1` | 顯示輸入錯誤，結束狀態為 `1` | 顯示「輸入錯誤」，結束狀態為 `1` |
| 指數重複 | `2 2 2 3 2` | 顯示輸入錯誤，結束狀態為 `1` | 顯示「輸入錯誤」，結束狀態為 `1` |
| 指數遞增 | `2 2 1 3 2` | 顯示輸入錯誤，結束狀態為 `1` | 顯示「輸入錯誤」，結束狀態為 `1` |
| 缺少指數 | `1 3`，然後結束輸入 | 顯示輸入錯誤，結束狀態為 `1` | 顯示「輸入錯誤」，結束狀態為 `1` |
| 項數不是數字 | `abc` | 顯示輸入錯誤，結束狀態為 `1` | 顯示「輸入錯誤」，結束狀態為 `1` |
| 選單及求值輸入錯誤 | `a` 輸入 `1 1 1`、`b` 輸入 `0`，先選 `10`，再選 `4` 輸入 `abc`，接著重選 `4` 輸入 `2` | 兩次錯誤都會提示並回到選單，最後能正常求值 | 印出無效選項和非數字提示，之後印出 `a(2) = 2`、`b(2) = 0`，選 `0` 正常退出 |

### 編譯與執行指令

在 homework3/src 資料夾中執行以下指令：

```powershell
g++ -std=c++23 -Wall -Wextra main.cpp -o main.exe
.\main.exe
```

範例輸入如下。前兩行是 $x+1$ 和 $x-1$，接著依序選加、減、乘、求值，代入 `2` 後選 `0` 退出。

```text
2 1 1 1 0
2 1 1 -1 0
1
2
3
4
2
0
```

以下是這組輸入實際擷取的完整輸出。測試以管線送入資料，畫面顯示程式的提示和結果。耗時是這次範例的顯示值，每次執行可能不同。

```text
輸入多項式a的項數，再來輸入係數/指數： 輸入多項式b的項數，再來輸入係數/指數： a = x + 1
b = x - 1

1. 相加 (+)
2. 相減 (-)
3. 相乘 (*)
4. 帶入 x
0. 退出
輸入： (x + 1) + (x - 1) = 2x
重複執行：2000 次
平均耗時：0.1653 微秒

1. 相加 (+)
2. 相減 (-)
3. 相乘 (*)
4. 帶入 x
0. 退出
輸入： (x + 1) - (x - 1) = 2
重複執行：2000 次
平均耗時：0.1648 微秒

1. 相加 (+)
2. 相減 (-)
3. 相乘 (*)
4. 帶入 x
0. 退出
輸入： (x + 1) * (x - 1) = x^2 - 1
重複執行：100 次
平均耗時：0.863 微秒

1. 相加 (+)
2. 相減 (-)
3. 相乘 (*)
4. 帶入 x
0. 退出
輸入： 請輸入 x: a(2) = 3
b(2) = 1
x = 2: 3

1. 相加 (+)
2. 相減 (-)
3. 相乘 (*)
4. 帶入 x
0. 退出
輸入：
```

### 效能量測

這次沿用 HW2 的計時方式。在選單選擇加、減或乘之後，先用 `chrono::steady_clock::now()` 記錄開始時間，同一組多項式重複運算，再把總時間換成微秒並除以重複次數。加法和減法各重複 2000 次，乘法重複 100 次。原本輸入的兩個多項式在每次運算都一樣，最後只印出一次算式和平均耗時。

計時範圍包含運算、把新結果指定給 `result`，以及指定後清理原本的結果。輸入資料、印算式和代入求值在計時範圍以外。

量測環境是 Windows（組建 10.0.26300.0）、Intel Core i9-12900H 和 MSYS2 g++ 16.1.0。量測時在 `src` 內用以下設定編譯並執行。

```powershell
g++ -std=c++23 -O2 -Wall -Wextra main.cpp -o main.exe
.\main.exe
```

每組的左右多項式各有 $n$ 項，指數都從 $n-1$ 排到 $0$。對於指數 $e$，左邊係數用 $1+(e\bmod 3)$，右邊係數用 $1+(e\bmod 2)$。每組重新執行程式 5 次，每次輸入同一組資料並依序選 `1`、`2`、`3`、`0`。表中的數字是這 5 次輸出的平均，每一欄的單位都是微秒／次。

| 左右各自項數 $n$ | 加法平均耗時 | 減法平均耗時 | 乘法平均耗時 |
| ---: | ---: | ---: | ---: |
| 10 | 0.559 | 0.364 | 14.884 |
| 20 | 1.221 | 0.827 | 59.603 |
| 40 | 2.463 | 1.604 | 210.837 |

這三組資料中，項數增加時，加法和減法的時間都跟著變長。乘法還要一輪一輪合併同類項，時間增加得更明顯。表中的耗時會隨機器和當時執行狀況改變。

## 申論及開發報告

HW2 是用陣列下標找下一項。這次我一開始不太懂 `poly.begin()` 回傳的是什麼，後來才理解，迭代器裡存的是節點的位置，要讀係數和指數時才用 `ai->coef`、`ai->exp`。一般串列走到 `nullptr` 就停，這次的環狀串列則是走回表頭就停。想清楚起點和終點後，我才比較容易看懂加減法的迴圈條件。

這次我先從 `ChainNode` 和普通的 `Chain` 開始，弄清楚 `first` 和 `link` 的關係，再接到環狀串列。原本我對解構子裡的條件不太熟。後來用兩個節點走了一遍，才看懂每圈要先把表頭接到下一個，之後才能刪掉目前的節點。當表頭的 `link` 指回自己，就表示資料節點清完了。

複製時，我先建立新的表頭，再用 `InsertBack()` 把每一項接到新串列。這樣改動原本的多項式時，副本還是保有自己的資料。`Polynomial` 裡可以把複製和清理交給 `poly`，是因為這條串列已經有自己的一套複製和解構程式。

運算部分沿用了 HW2 比較指數和合併同類項的想法。加減法改用 `ai`、`bi` 記錄走到哪一項。乘法仍是先把一輪的乘積存進 `temp`，再交給加法合併。減法容易漏掉右邊剩下的項要變號，所以我把這個情況獨立放進測試表。

目前輸入要自己照指數遞減排列，程式沒有自動排序或合併輸入的重複指數。節點用 `delete` 釋放，還沒做 Available Lists 加分項。係數和指數的運算也沒有另外處理超出 `int` 範圍的情況，求值則使用 `float`，會受到浮點數精度限制。
