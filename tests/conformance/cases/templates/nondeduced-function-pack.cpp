/* cf-test
purpose = "An explicit non-final function pack reserves its own slots before deduction of later function parameters."
clauses = ["temp.deduct.type", "temp.deduct.call", "temp.arg.explicit", "temp.variadic", "temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class... Ts, class Last> constexpr int sum(Ts... xs, Last last) {
  return (0 + ... + xs) + last;
}
template <class... Ts> constexpr int count(Ts... xs, int last = 42) {
  return last + static_cast<int>(sizeof...(xs));
}
template <class... Ts, class Last>
constexpr int insert(int first, const Ts &...xs, Last last) {
  return first + (0 + ... + xs) + last;
}
template <class... A, class... B>
constexpr int difference(A... first, int offset, B... second) {
  return (0 + ... + first) + offset - (0 + ... + second);
}
template <class... Arg>
concept CanSum = requires(Arg... xs) { sum(xs...); };
static_assert(CanSum<int> && !CanSum<int, int>);
static_assert(sum(42) == 42);
static_assert(sum<short, long>(10, 11, 21) == 42);
static_assert(count() == 42 && count(42) == 42);
static_assert(count<int, int>(5, 6, 40) == 42);
static_assert(insert(2, 40) == 42 && insert<short, long>(1, 20, 20, 1) == 42);
static_assert(difference(45, 1, 2) == 42);
static_assert(difference<int, int>(20, 22, 1, 1) == 42);
constexpr int (*fp)(int, long) = sum<int>;
static_assert(fp(10, 32L) == 42);
int main() { return insert<int, long>(5, 20, 10L, 7); }
