template <class T, int N> struct Buffer {
    T elements[N];
    constexpr T& operator[](int i) { return elements[i]; }
};
constexpr int compute(int arg) {
    Buffer<int, 4> b{{1, 2, 3, 4}};
    b[arg] *= 10;
    int answer = 0;
    for (const auto& e : b.elements)
        answer += e;
    return answer;
}
static_assert(compute(1) == 28);
int main() {
    return compute(2);
}
