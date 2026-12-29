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
