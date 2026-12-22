#include <cstdio>
int calls = 0;
int value(int n) {
    std::putchar('0' + n);
    ++calls;
    return n;
}
struct Sequence {
    int n;
    Sequence(int v) : n(value(v)) {}
    ~Sequence() { std::putchar('a' + n - 1); }
};
int next(int n) {
    static Sequence local(n);
    return local.n;
}
void unused() {
    static Sequence never(5);
}
Sequence first(1);
int middle = value(2);
Sequence last(3);
int main() {
    if (calls != 3 || first.n != 1 || middle != 2 || last.n != 3) return 1;
    if (next(4) != 4 || next(5) != 4 || calls != 4) return 2;
    std::putchar('!');
    return 42;
}
