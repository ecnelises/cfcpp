extern "C" int puts(const char*);
namespace test {
template <class T> constexpr T max(T a, T b) {
    return a > b ? a : b;
}
constexpr int fact(int n) {
    return n <= 1 ? 1 : n * fact(n - 1);
}
struct Vec {
    int x;
    int y;
    constexpr Vec(int a, int b) : x(a), y(b) {}
    constexpr int dot(const Vec& rhs) const { return x * rhs.x + y * rhs.y; }
};
constexpr int run() {
    Vec a{3, 4};
    Vec b(4, 5);
    int answer = a.dot(b);
    int xs[4] = {1, 2, 3, 4};
    for (const auto& v : xs)
        answer += v;
    return max(answer, 40);
}
} // namespace test
static_assert(test::fact(5) == 120);
static_assert(test::run() == 42);
int main() {
    puts("hello cfcpp");
    return test::run();
}
