
#include <string>
#include <cstring>
#include <iostream>
#include <cstdio>
#include <cstdlib>
using namespace std;

class mystring
{
private:
    char *ch = nullptr;
    int len = 0;

public:

    mystring()
    {
        ch = nullptr;
        len = 0;
    }
    mystring(int _len, int c)
    {
        len = _len;
        if (len > 0) {
            ch = new char[len];
            for (int i = 0; i < len; ++i)
                ch[i] = (char)c;
        } else {
            ch = nullptr;
        }
    }
    mystring(const string &c)
    {
        len = c.length();
        if (len > 0) {
            ch = new char[len];
            for (int i = 0; i < len; ++i)
                ch[i] = c[i];
        } else {
            ch = nullptr;
        }
    }
    mystring(const mystring &other)
    {
        len = other.len;
        if (len > 0) {
            ch = new char[len];
            memcpy(ch, other.ch, len);
        } else {
            ch = nullptr;
        }
    }
    mystring& operator=(const mystring &other) {
        if (this != &other) {
            if (ch) delete[] ch;
            len = other.len;
            if (len > 0) {
                ch = new char[len];
                memcpy(ch, other.ch, len);
            } else {
                ch = nullptr;
            }
        }
        return *this;
    }
    ~mystring()
    {
        if (ch)
        {
            delete[] ch;
            ch = nullptr;
        }
    }

    char operator[](int x) const
    {
        if (x < 0 || x >= len)
            return '\0';
        return ch[x];
    }

    bool operator<(const mystring &other) const
    {
        int min_l = (len < other.len) ? len : other.len;
        for (int i = 0; i < min_l; ++i)
        {
            if (ch[i] < other.ch[i])
                return true;
            if (ch[i] > other.ch[i])
                return false;
        }
        return len < other.len;
    }

    void ADD(const mystring &other)
    {
        int new_len = len + other.len;
        if (new_len == 0) {
            if (ch) delete[] ch;
            ch = nullptr;
            len = 0;
            return;
        }
        char *new_ch = new char[new_len];
        if (len > 0)
            memcpy(new_ch, ch, len);
        if (other.len > 0)
            memcpy(new_ch + len, other.ch, other.len);
        if (ch) delete[] ch;
        ch = new_ch;
        len = new_len;
    }

    void out() const
    {
        for (int i = 0; i < len; ++i)
            putchar(ch[i]);
    }

    int get_len() const
    {
        return len;
    }
};

string str_in1, str_in2;
int n, id;
int main()
{
    if (!(cin >> id)) return 0;
    if (id == 1)
    {
        mystring str1(100,'a');
        str1.out(); puts("");
        // cout << str1 << endl;
    }
    else if (id == 2)
    {
        cin >> str_in1;
        mystring str2 = str_in1;
        cin >> n;
        for (int i = 0, x; i < n; ++ i)
        {
            cin >> x;
            cout << str2[x] << endl;
        }
    }
    else if (id == 3)
    {
        cin >> str_in1 >> str_in2;
        mystring str2 = str_in1;
        mystring str3 = str_in2;
        cout << (int)(str2 < str3) << endl;
    }
    else if (id == 4)
    {
        cin >> str_in1 >> str_in2;
        mystring str2 = str_in1;
        mystring str3 = str_in2;
        str2.ADD(str3);
        str2.out(); puts("");
        // cout << str2 << endl;
    }
    else
    {
        if (!(cin >> str_in1 >> str_in2)) return 0;
        mystring str2 = str_in1;
        mystring str3 = str_in2;
        if (!(cin >> n)) return 0;
        for (int i = 0, x; i < n; ++ i)
        {
            if (!(cin >> x)) break;
            cout << str3[x] << endl;
        }
        cout << str2.get_len() << " " << str3.get_len() << endl;
        cout << (int)(str2 < str3) << endl;
        str2.ADD(str3);
        str2.out(); puts("");
        // cout << str2 << endl;
        cout << str2.get_len() << endl;
    }
    return 0;
}
