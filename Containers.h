#ifndef CONTAINERS_H
#define CONTAINERS_H

#include <string>
#include <cstdlib>

// short note: own containers, no STL is used anywhere in this project

inline std::string inttostring(int value)
{
    if (value == 0)
    {
        return "0";
    }
    bool negative = false;
    if (value < 0)
    {
        negative = true;
        value = -value;
    }
    std::string reversed = "";
    while (value > 0)
    {
        char digit = (char)('0' + (value % 10));
        reversed = reversed + digit;
        value = value / 10;
    }
    std::string result = "";
    if (negative)
    {
        result = result + "-";
    }
    int i = (int)reversed.size() - 1;
    while (i >= 0)
    {
        result = result + reversed[i];
        i = i - 1;
    }
    return result;
}

template <typename T>
class dynarray
{
private:
    T* data;
    int used;
    int cap;

    void grow()
    {
        int newcap = cap * 2;
        T* newdata = new T[newcap];
        int i = 0;
        while (i < used)
        {
            newdata[i] = data[i];
            i = i + 1;
        }
        delete[] data;
        data = newdata;
        cap = newcap;
    }

public:
    dynarray()
    {
        cap = 8;
        used = 0;
        data = new T[cap];
    }

    ~dynarray()
    {
        delete[] data;
    }

    dynarray(const dynarray& other)
    {
        cap = other.cap;
        used = other.used;
        data = new T[cap];
        int i = 0;
        while (i < used)
        {
            data[i] = other.data[i];
            i = i + 1;
        }
    }

    dynarray& operator=(const dynarray& other)
    {
        if (this != &other)
        {
            delete[] data;
            cap = other.cap;
            used = other.used;
            data = new T[cap];
            int i = 0;
            while (i < used)
            {
                data[i] = other.data[i];
                i = i + 1;
            }
        }
        return *this;
    }

    void push(T value)
    {
        if (used == cap)
        {
            grow();
        }
        data[used] = value;
        used = used + 1;
    }

    T get(int index) const
    {
        return data[index];
    }

    void set(int index, T value)
    {
        data[index] = value;
    }

    int size() const
    {
        return used;
    }

    bool empty() const
    {
        return used == 0;
    }

    void clear()
    {
        used = 0;
    }

    T removeat(int index)
    {
        T value = data[index];
        int i = index;
        while (i < used - 1)
        {
            data[i] = data[i + 1];
            i = i + 1;
        }
        used = used - 1;
        return value;
    }
};

class intqueue
{
private:
    int data[128];
    int frontpos;
    int backpos;

public:
    intqueue()
    {
        frontpos = 0;
        backpos = 0;
    }

    void push(int value)
    {
        data[backpos] = value;
        backpos = backpos + 1;
    }

    int pop()
    {
        int value = data[frontpos];
        frontpos = frontpos + 1;
        return value;
    }

    int front()
    {
        return data[frontpos];
    }

    bool empty()
    {
        return frontpos == backpos;
    }

    int size()
    {
        return backpos - frontpos;
    }

    void clear()
    {
        frontpos = 0;
        backpos = 0;
    }
};

class intstack
{
private:
    int data[128];
    int toppos;

public:
    intstack()
    {
        toppos = 0;
    }

    void push(int value)
    {
        data[toppos] = value;
        toppos = toppos + 1;
    }

    int pop()
    {
        toppos = toppos - 1;
        return data[toppos];
    }

    int top()
    {
        return data[toppos - 1];
    }

    bool empty()
    {
        return toppos == 0;
    }

    int size()
    {
        return toppos;
    }

    void clear()
    {
        toppos = 0;
    }
};

struct heapitem
{
    int key;
    int node;
};

class minheap
{
private:
    heapitem data[256];
    int used;

    void swapitems(int a, int b)
    {
        heapitem temp = data[a];
        data[a] = data[b];
        data[b] = temp;
    }

public:
    minheap()
    {
        used = 0;
    }

    void push(int key, int node)
    {
        data[used].key = key;
        data[used].node = node;
        int i = used;
        used = used + 1;
        while (i > 0)
        {
            int parent = (i - 1) / 2;
            if (data[parent].key <= data[i].key)
            {
                break;
            }
            swapitems(parent, i);
            i = parent;
        }
    }

    heapitem pop()
    {
        heapitem result = data[0];
        used = used - 1;
        data[0] = data[used];
        int i = 0;
        while (true)
        {
            int left = i * 2 + 1;
            int right = i * 2 + 2;
            int smallest = i;
            if (left < used && data[left].key < data[smallest].key)
            {
                smallest = left;
            }
            if (right < used && data[right].key < data[smallest].key)
            {
                smallest = right;
            }
            if (smallest == i)
            {
                break;
            }
            swapitems(i, smallest);
            i = smallest;
        }
        return result;
    }

    bool empty()
    {
        return used == 0;
    }

    int size()
    {
        return used;
    }

    void clear()
    {
        used = 0;
    }
};

class unionfind
{
private:
    int parent[64];
    int rankvalue[64];
    int total;

public:
    unionfind()
    {
        total = 0;
    }

    void init(int count)
    {
        total = count;
        int i = 0;
        while (i < total)
        {
            parent[i] = i;
            rankvalue[i] = 0;
            i = i + 1;
        }
    }

    int findroot(int x)
    {
        while (parent[x] != x)
        {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    bool unite(int a, int b)
    {
        int roota = findroot(a);
        int rootb = findroot(b);
        if (roota == rootb)
        {
            return false;
        }
        if (rankvalue[roota] < rankvalue[rootb])
        {
            parent[roota] = rootb;
        }
        else if (rankvalue[roota] > rankvalue[rootb])
        {
            parent[rootb] = roota;
        }
        else
        {
            parent[rootb] = roota;
            rankvalue[roota] = rankvalue[roota] + 1;
        }
        return true;
    }

    bool connected(int a, int b)
    {
        return findroot(a) == findroot(b);
    }
};

#endif
