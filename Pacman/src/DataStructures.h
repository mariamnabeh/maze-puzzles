#pragma once

template <typename T>
class Stack {
public:
    explicit Stack(int capacity = 64) : data_(new T[capacity]), cap_(capacity), n_(0) {}
    ~Stack() { delete[] data_; }
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const T& v) { if (n_ == cap_) grow(); data_[n_++] = v; }
    T pop()               { return data_[--n_]; }
    const T& top() const  { return data_[n_ - 1]; }
    bool empty() const    { return n_ == 0; }
    int  size()  const    { return n_; }
    void clear()          { n_ = 0; }

private:
    T* data_; int cap_; int n_;
    void grow() {
        int nc = cap_ * 2;
        T* b = new T[nc];
        for (int i = 0; i < n_; ++i) b[i] = data_[i];
        delete[] data_; data_ = b; cap_ = nc;
    }
};

template <typename T>
class Queue {
public:
    explicit Queue(int capacity = 64) : data_(new T[capacity]), cap_(capacity), head_(0), n_(0) {}
    ~Queue() { delete[] data_; }
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void enqueue(const T& v) { if (n_ == cap_) grow(); data_[(head_ + n_) % cap_] = v; ++n_; }
    T dequeue()              { T v = data_[head_]; head_ = (head_ + 1) % cap_; --n_; return v; }
    const T& front() const   { return data_[head_]; }
    bool empty() const       { return n_ == 0; }
    int  size()  const       { return n_; }

private:
    T* data_; int cap_; int head_; int n_;
    void grow() {
        int nc = cap_ * 2;
        T* b = new T[nc];
        for (int i = 0; i < n_; ++i) b[i] = data_[(head_ + i) % cap_];
        delete[] data_; data_ = b; cap_ = nc; head_ = 0;
    }
};
