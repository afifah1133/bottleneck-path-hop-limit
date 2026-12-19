#include <bits/stdc++.h>
using namespace std;

static string buf;
static size_t p = 0;

[[noreturn]] static void fail(const string &msg) {
    fprintf(stderr, "INVALID: %s (at byte %zu)\n", msg.c_str(), p);
    exit(1);
}

static long long readInt(long long lo, long long hi, const char *name) {
    size_t st = p;
    if (p >= buf.size() || !isdigit((unsigned char)buf[p])) fail(string("expected integer for ") + name);
    if (buf[p] == '0' && p + 1 < buf.size() && isdigit((unsigned char)buf[p + 1])) fail("leading zero");
    long long x = 0;
    while (p < buf.size() && isdigit((unsigned char)buf[p])) {
        x = x * 10 + (buf[p] - '0');
        p++;
        if (p - st > 12) fail("number too long");
    }
    if (x < lo || x > hi) fail(string(name) + " out of range");
    return x;
}

static void expect(char c) {
    if (p >= buf.size() || buf[p] != c) fail(string("expected '") + (c == '\n' ? "\\n" : string(1, c)) + "'");
    p++;
}

int main() {
    ostringstream ss;
    ss << cin.rdbuf();
    buf = ss.str();

    const long long MAXN = 200000, MAXM = 200000, MAXW = 1000000000;
    long long n = readInt(2, MAXN, "N");
    expect(' ');
    long long m = readInt(0, MAXM, "M");
    expect(' ');
    readInt(1, n, "L");
    expect('\n');
    for (long long i = 0; i < m; i++) {
        long long u = readInt(1, n, "u");
        expect(' ');
        long long v = readInt(1, n, "v");
        expect(' ');
        readInt(1, MAXW, "w");
        expect('\n');
        if (u == v) fail("self loop");
    }
    if (p != buf.size()) fail("trailing buf");
    return 0;
}
