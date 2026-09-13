#pragma once

#include <cstdio>
#include <string>

template <unsigned int SZ=1<<18>
struct FastIO {
    char ibuf[SZ], obuf[SZ];
    int ipos = 0, ilen = 0, opos = 0;

    ~FastIO() { flush(); }

    inline char gc() {
        if(ipos == ilen) {
            ilen = fread(ibuf, 1, SZ, stdin);
            ipos = 0;
            if(ilen == 0) return 0;
        }
        return ibuf[ipos++];
    }

    inline void pc(char c) {
        if(opos == SZ) flush();
        obuf[opos++] = c;
    }

    inline void flush() {
        fwrite(obuf, 1, opos, stdout);
        opos = 0;
    }

    template<class T>
    void read(T &x) {
        char c = gc();
        while(c != '-' && (c < '0' || '9' < c)) c = gc();

        bool neg = false;
        if(c == '-') {
            neg = true;
            c = gc();
        }

        x = 0;
        while('0' <= c && c <= '9') {
            x = x * 10 + (c - '0');
            c = gc();
        }
        if(neg) x = -x;
    }

    void read(std::string &s) {
        char c = gc();
        while(c <= ' ') c = gc();
        s.clear();
        while(c > ' ') {
            s += c;
            c = gc();
        }
    }

    void read(char &c) {
        c = gc();
        while(c <= ' ') c = gc();
    }

    template<class T, class... Ts>
    void read(T &x, Ts&... xs) {
        read(x);
        read(xs...);
    }

    template<class T>
    void write(T x, char end = 0) {
        if(x == 0) {
            pc('0');
        } else {
            if(x < 0) {
                pc('-');
                x = -x;
            }
            char s[24];
            int n = 0;
            while(x) {
                s[n++] = char('0' + x % 10);
                x /= 10;
            }
            while(n) pc(s[--n]);
        }
        if(end) pc(end);
    }

    void write(const std::string &s, char end = 0) {
        for(char c : s) pc(c);
        if(end) pc(end);
    }

    void write(const char *s) {
        while(*s) pc(*s++);
    }
};