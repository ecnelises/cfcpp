constexpr int invoke(int (*f)(int), int n) {
    return f(n);
}
constexpr int (*twice)(int) = [](auto n) { return n + n; };
static_assert(invoke(twice, 21) == 42);
constexpr int run() {
    auto first = +[](int x) { return x + 3; };
    auto second = [](int x) { return x * 2; };
    int (*p)(int) = second;
    return invoke(first, 17) + p(11);
}
static_assert(run() == 42);
int main() {
    return run() + invoke(twice, 0);
}
