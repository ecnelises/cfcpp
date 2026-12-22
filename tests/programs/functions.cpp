constexpr int twice(int x) {
    return 2 * x;
}
constexpr long twice(long x) {
    return 2 * x + 1;
}
constexpr int apply(int (*f)(int), int x) {
    return f(x);
}
constexpr int inc(int x) {
    return x + 1;
}
int main() {
    int n = apply(inc, 3);
    return twice(n) + static_cast<int>(twice(4L));
}
