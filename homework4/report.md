# 41243215

Homework 4 — Sparse Matrices

## Problem Description and Solution

Exercise 8 asks for a sparse matrix implementation using the circular linked lists in Section 4.9 of the textbook. I implemented all nine functions listed in Exercise 6. They cover input, output, copying, assignment, node recycling, addition, subtraction, multiplication, and transpose.

### Data representation

The $5 \times 4$ matrix in Figure 4.25 on page 217 has 20 positions. Only six need data nodes. Both row and column indices start at zero.

```text
2 0 0 0
4 0 0 3
0 0 0 0
8 0 0 1
0 0 6 0
```

A `Triple` has three fields, `row`, `col`, and `value`. For example, the third nonzero entry `(1,3,3)` stores the value 3 at row 1, column 3. Each nonzero entry has one node. Row and column traversals visit that same node.

| Node | Contents | Links |
| --- | --- | --- |
| Main header `H` | Its `triple` stores the row, column, and nonzero counts, here `(5,4,6)` | `right` points to the first header, or back to H when there are no headers |
| Headers `H0` through `H4` | `head` is `true` and the active member of the `union` is `next` | `right` starts a row, `down` starts a column, and `next` leads to the next header |
| Data node | `head` is `false` and the active member is `triple` | `right` advances along the row and `down` advances along the column. Each list ends at its own header |

The letters `a` through `f` identify the six nodes. From `b`, following `right` reaches `c` and following `down` reaches `d`. Row 2 and column 1 are empty, so their respective links point back to the header.

```text
a=(0,0,2)    b=(1,0,4)    c=(1,3,3)
d=(3,0,8)    e=(3,3,1)    f=(4,2,6)

H --right--> H0 --next--> H1 --next--> H2 --next--> H3 --next--> H4 --next--> H

right                     down
H0 → a → H0               H0 → a → b → d → H0
H1 → b → c → H1           H1 → H1
H2 → H2                   H2 → f → H2
H3 → d → e → H3           H3 → c → e → H3
H4 → f → H4               H4 → H4  (unused)
```

Exercise 6 describes a second representation with one list in row order and another in column order. Below is the same example in that representation. Both lists share header `S` and the same six data nodes. A separate node `D` records the dimensions.

```text
D = (5,4)
right   S → a → b → c → d → e → f → S
down    S → a → b → d → f → c → e → S
```

### Solution strategy

1. **Build the lists.** `Matrix(int rows, int cols)` creates the main header and `max(rows, cols)` row and column headers. `Builder` keeps `last` at the end of the current row and `tail[j]` at the end of column $j$. Each insertion links the node into both lists and immediately closes each list at its own header.
2. **Read and write.** `operator>>` checks the coordinates, order, and value of each line before adding the entry to a temporary matrix. It swaps the main headers only after a successful read. A failed read leaves the original matrix intact. `operator<<` writes the dimensions and walks each row in order.
3. **Copy and assign.** The copy constructor creates separate headers and appends each entry to the new matrix. `operator=` checks for self-assignment, copies the source, and swaps the main headers. When the temporary matrix goes out of scope, its destructor recycles the old nodes.
4. **Recycle and reuse.** The destructor returns the main header and then each complete row to the shared available-space list `av`. `GetNode()` takes a node from that list and resets its contents and links. It calls `new` only when the list is empty. At program exit, `Cleanup` calls `delete` on the remaining nodes.
5. **Add and subtract.** `Combine()` scans corresponding rows together. It processes the smaller column index first. At equal indices, it combines the two values and skips a zero result. Subtraction also negates entries found only in $B$.
6. **Multiply.** For $C_{ij}$, follow `right` along row $i$ of $A$ and `down` along column $j$ of $B$. Compare the column index in $A$ with the row index in $B$. Advance the smaller index. When they match, add the product to the running sum and advance both pointers.
7. **Transpose.** Visit the columns of the original matrix in order, each from top to bottom. Changing `(row, col, value)` to `(col, row, value)` then produces the new entries in row order.

### Input and controls

Enter `rows cols` on the first line, followed by one `row col value` triple per line. Rows must be in non-decreasing order, with strictly increasing column indices within each row. Dimensions may be zero. Values can be positive or negative. Explicit zeros, duplicate coordinates, and out-of-range indices are invalid.

- Each input file must contain exactly one matrix. After the declared number of entries or the terminating blank line, `ReadMatrixFile()` accepts only whitespace. A file may end immediately after its last entry.
- For keyboard input, enter a blank line after each matrix. An all-zero matrix needs only the dimensions and a blank line.
- The textbook format `rows cols terms` also works. Enter exactly `terms` triples without a blank-line delimiter. For example, `2 3 0` represents an all-zero $2 \times 3$ matrix.

`operator<<` writes `rows cols` followed by the nonzero entries. A single matrix can be read back at the end of the file. To write two matrices to the same stream, use `ss << a << '\n' << b;` and then `ss >> ra >> rb;`. The extra newline creates a blank line between matrices. Without it, the reader treats the second header as another triple.

| Choice | Operation | Dimension requirement |
| --- | --- | --- |
| `1`, `2` | $A+B$, $A-B$ | The two matrices must have equal dimensions |
| `3` | $A\times B$ | The column count of $A$ must equal the row count of $B$ |
| `4`, `5` | Transpose $A$ or $B$, respectively | Any rectangular matrix |
| `0` | Exit | None |

An invalid choice, incompatible dimensions, or an out-of-range arithmetic result produces a message and returns to the menu. Failure to read either initial matrix ends the program with exit code 1.

## Implementation

| File | Purpose |
| --- | --- |
| [src/Matrix.h](src/Matrix.h) | Defines `Triple`, `MatrixNode`, and `Matrix`. Handles links, I/O, memory management, and arithmetic |
| [src/main.cpp](src/main.cpp) | Handles keyboard and file input, the menu, result display, and timing |

I used Programs 4.29–4.31 on pages 219, 221, and 222 of `Fundamentals of Data Structures in C++` for the node structure and destructor. The textbook temporarily uses `next` for column tails. I used a separate `tail` array so that `next` always connects the headers. If input fails partway through a matrix, its destructor can still reach and recycle every row.

Assignment changes the left operand, so `operator=` has no trailing `const`. It takes a `const Matrix&` and returns a `Matrix&` to support chained assignment. The merge strategy, copy-and-swap assignment, and menu timing follow Homework 3.

`MaxInt` and `MinInt` bound each stored value. `MaxSum` and `MinSum` bound the running sum in multiplication. For example, `~0U` sets every bit of an unsigned integer to 1. Shifting it right by one gives the largest signed `int`. The minimum is `-MaxInt - 1`. Starting with `~0ULL` gives the bounds for `long long`.

The source code and the captured console output below retain the original Chinese messages so they can be compared directly with the submitted files.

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

## Performance Analysis

Let $A$ have $m$ rows, $n$ columns and $a$ nonzero entries. Set $p=\max(m,n)$. Matrix $B$ has $b$ nonzero entries and dimensions $n\times k$ for multiplication. Let $z$ be the number of nonzero entries in the result, $q$ the number of headers in the old destination excluding its main header, and $f$ the number of nodes on the available-space list at program exit.

The table assumes $m,n,k\ge 1$ and counts the result and temporary arrays. Reading, writing or computing with one number takes constant time. Constructing, copying or destroying a $0\times 0$ matrix takes $O(1)$ time. Replacing an existing matrix with an empty one still costs $O(1+q)$ to recycle its headers. A matrix with only one zero dimension, such as $0\times n$, still has $n$ headers when $n>0$.

| Operation | Time | Extra space | Reason |
| --- | --- | --- | --- |
| Default construction, `GetNode()`, `Reset()` | $O(1)$ | $O(1)$ | Handle one node |
| Construct a matrix of given dimensions | $O(p)$ | $O(p)$ | Create $p$ headers |
| `operator>>` | $O(p+a+q)$ | $O(p+a)$ | Build in order and recycle the previous contents on success |
| `operator<<` | $O(m+a)$ | $O(1)$ | Visit each row using a fixed number of pointers |
| Copy constructor | $O(p+a)$ | $O(p+a)$ | Allocate separate headers and entries |
| `operator=` | $O(p+a+q)$ | $O(p+a)$ | Copy the source and recycle the old contents. Self-assignment takes $O(1)$ |
| `~Matrix()` | $O(p)$ | $O(1)$ | Visit each header once |
| `operator+`, `operator-` | $O(p+a+b)$ | $O(p+z)$ | Merge in order, with $z\leq a+b$ |
| `operator*` | $O(m+k+ka+mb)$ | $O(m+k+z)$ | Match indices in nonempty rows against the columns |
| `Transpose()` | $O(p+a)$ | $O(p+a)$ | Read by column and build the new rows in order |
| `Cleanup` at exit | $O(f)$ | $O(1)$ | Release the $f$ nodes remaining on the available-space list |

### Addition, subtraction, and multiplication

Each comparison in addition or subtraction advances at least one pointer. When one side finishes, the algorithm visits the remaining entries on the other side once. The total number of data nodes visited is at most $a+b$. Header creation and empty rows also contribute to the running time.

To compute $C_{ij}$, the two pointers visit at most $r_i+c_j$ entries, where $r_i$ counts the entries in row $i$ of $A$ and $c_j$ counts those in column $j$ of $B$. Each entry of $A$ can be visited up to $k$ times and each entry of $B$ up to $m$ times. The program skips empty rows of $A$. Since each nonempty row contains at least one entry, $A$ has at most $a$ nonempty rows. Checking all $k$ column headers of $B$ for each of these rows takes at most $ka$ checks. Including the time to create the result headers gives $O(m+k+ka+mb)$. For dense inputs, the running time is $O(mnk)$.

### Comparing the two representations

Exercise 6 links the same entries in two orders, one by row and one by column. In Figure 4.25, following `right` from node `c` in row 1 takes us straight to node `d` in row 3. Comparing their row indices tells us that row 2 is empty. In my implementation, each row has a header. When the `right` link of `H2` points back to `H2`, I know immediately that I can skip row 2 during multiplication.

The shared lists take $O(1+a)$ space. Printing the matrix takes $O(1+a)$ time because one pass along `right` is enough. My implementation uses $p$ additional headers, so it takes $O(p+a)$ space and $O(m+a)$ time to print the rows. The headers mark the start and end of each row and column during multiplication. To compute the same dot products with shared lists, I would need to record the starting points or compare coordinates as I go to detect row and column changes.

If the shared lists also use an array to track column tails, reading or copying takes $O(n+a)$. The transpose has $m$ columns, so building it takes $O(m+a)$. For addition and subtraction, merging the sorted lists takes $O(1+a+b)$, or $O(n+a+b)$ including the column links. Assignment also recycles the old list. With a pointer to its tail, the entire list can be returned in one step. The timings below cover only the implementation used in this assignment.

## Testing and Verification

### Test cases

Each `(r,c,v)` below denotes a nonzero entry. The program prints only the dimensions for an all-zero matrix.

| Case | Input or operation | Expected result | Observed result |
| --- | --- | --- | --- |
| Cancellation in addition | Choice `1` in the example below | Both diagonal entries cancel | Only `(0,1,3)` and `(1,0,4)` remain |
| Entry only in $B$ | Choice `2` | Negate `(1,0,4)` from $B$ | Its value is `-4` and the result has four entries |
| Accumulating products | Choice `3` | Top-left entry $2(-2)+3(4)=8$ | The four values are `8,3,-4,-1` in order |
| Rectangular transpose | Transpose Figure 4.25 | $4 \times 5$ with empty row 1 | `(0,0,2) (0,1,4) (0,3,8) (2,4,6) (3,1,3) (3,3,1)` |
| Zero dot product | Row `[1,-1]` times column `[3,3]` | The products cancel | Only `1 1` printed |
| Zero dimensions | $3 \times 0$ times $0 \times 4$, then a $0 \times 0$ case | Preserve result dimensions | Only `3 4` and `0 0` respectively |
| Copy and assignment | Copy Figure 4.25 twice, then replace the original with `1 1` and `0 0 7` | Copies stay unchanged | The original contains 7 and each copy keeps all six entries |
| Self-assignment | `a = a` | Unchanged contents | Identical output before and after |
| Invalid input | Negative sizes, bad coordinates, zeros, duplicates, wrong order, missing fields and entries | Fail without changing the old value | All 24 cases passed |
| Dimension mismatch | Add, subtract, and multiply a $2 \times 3$ matrix and a $3 \times 2$ matrix | Reject addition and subtraction, allow multiplication | Two messages, then `(0,0,5) (1,1,-6)` |
| File and menu errors | Missing file, then a separate run with an invalid choice and a retry | Exit on file error and allow menu retry | File error returned 1 and menu retry succeeded |
| Extra file data | `1 1 0` followed by `0 0 9`, or `bad` after a terminating blank line | Reject either file | Both cases returned 1 for either input file |
| Trailing whitespace | Spaces and tabs after the last entry, or no final newline | Accept both endings | Both matrices loaded and the menu opened |
| Integer limits | `2147483647 + 1` and the sum of two $(-2^{31})^2$ products | Stop the out-of-range operation | Detected the `int` and `long long` limits respectively |

I used the example below to check whether transposing a matrix twice gives back the original. I selected `4` to transpose $A$, restarted the program, and entered the same $A$. For $B$, I entered the transpose from the first run. Choosing `5` produced `(0,0,2)`, `(0,1,3)`, and `(1,1,-1)` in order, exactly matching the original $A$.

With the original $A$ and $B$ from the example, I selected `1, 3, 1, 0` in order. The first sum had two nonzero entries and the product had four. Adding again gave just `(0,1,3)` and `(1,0,4)`, the same two entries as before. This checks whether any old entries remain when the same `result` object goes from four entries back to two.

### Build and run

Compile in `homework4/src` using PowerShell. Run without arguments for keyboard input.

```powershell
g++ -std=c++23 -Wall -Wextra main.cpp -o main.exe
.\main.exe
```

To read from files, run `.\main.exe A.txt B.txt` and select operations from the keyboard. In the dimension mismatch test above, file A contains `2 3` followed by `(0,0,2) (0,2,3) (1,1,-1)`. File B contains `3 2` followed by `(0,0,4) (1,1,6) (2,0,-1)`. Write each triple on its own line with spaces between the numbers and no parentheses or commas.

The keyboard example below has a blank line after each matrix. It selects all five operations and then exits with 0.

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

This is the complete console output captured with the sample input redirected to the optimized build below. The Chinese prompts ask for the two matrices and a choice. Each result ends with the repetition count and the mean time in microseconds. Timings vary between runs.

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

### Timing measurements

The test machine ran Windows build 10.0.26300.0 with an Intel Core i9-12900H and MSYS2 g++ 16.1.0. I used the following build for timing.

```powershell
g++ -std=c++23 -O2 -Wall -Wextra main.cpp -o main.exe
.\main.exe
```

As in Homework 3, the timer uses `chrono::steady_clock`. Addition, subtraction, and transpose repeat up to 2,000 times each. Multiplication repeats up to 100 times. After each operation the program checks the elapsed time. Once the total reaches 250 milliseconds it stops repeating and uses the actual count for the average. Timing includes arithmetic, result assignment, recycling the previous nodes, and checking elapsed time. It excludes input and display.

Both inputs are $n\times n$ with two entries per row. Row $i$ of $A$ has 2 in column $i$ and 1 in column $(i+1)\bmod n$. $B$ has −2 on the diagonal and 3 in column $(i+2)\bmod n$. Each row is entered in ascending column order. For each size I ran the program five times with choices `1, 2, 3, 4, 0`. All runs reached their full repetition counts. The table gives the mean of the five runs in microseconds per operation.

| $n$ | Entries per input | Addition | Subtraction | Multiplication | Transpose $A$ |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 10 | 20 | 0.276 | 0.319 | 0.665 | 0.269 |
| 20 | 40 | 0.585 | 0.722 | 2.156 | 0.551 |
| 40 | 80 | 1.139 | 1.315 | 5.869 | 1.075 |
| 80 | 160 | 2.476 | 3.166 | 16.957 | 2.423 |

As the side length grew from 10 to 80, the nonzero count in each input grew from 20 to 160. Addition cancels the entire diagonal, leaving $2n$ entries. Subtraction retains $3n$. Multiplication checks every column of $B$ for each nonempty row, even with only two entries per row. Its time grew more quickly than the time for transposition. These results apply to this input pattern and test environment.

## Discussion and Development Report

In Homework 3, one direction was enough to merge polynomial terms in exponent order. A matrix also needs column access. In Figure 4.25, moving right from `(1,0,4)` reaches 3 in the same row. Moving down from that same node reaches 8 in its column. When adding a node, I have to set both links so that these two traversals agree.

The detail that matters most in multiplication is the index. Suppose a row of $A$ is `[2,0,3]` and a column of $B$ is `[4,6,0]`. Their stored values are 2 and 3 on one side and 4 and 6 on the other. Pairing the second stored entries would add an incorrect $3\times6$. The 3 is at index 2 and the 6 is at index 1. Only index 0 matches, so the answer is 8.

The original header loop used `for(int i; ... )` without an initial value for `i`. Reading this uninitialized variable caused undefined behavior. The revised constructor links `next` as it creates the headers. A separate array tracks column tails for `down`. Empty rows and columns both start and end at their own headers.

This assignment also adds the available-space list that Homework 3 did not use. Consider `H0 → 5 → 8 → H0`. Save the pointer to 5, connect the right link of `H0` to the old `av`, and set `av` to 5. The list becomes `5 → 8 → H0 → old av`. Every entry already belongs to a row. Recycling through the columns as well would return each data node twice. This explains why the destructor only needs to splice the rows.

The program requires sorted input and retains recycled nodes until reuse or program exit. A large matrix can therefore leave memory reserved while the program processes smaller inputs. For nearly dense data, coordinates and pointers also add overhead to each entry. Values use 32-bit integers, and multiplication accumulates products in 64-bit integers. An out-of-range intermediate sum stops the operation.
