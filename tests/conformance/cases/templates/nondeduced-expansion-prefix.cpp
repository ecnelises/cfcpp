/* cf-test
purpose = "A fixed prefix in a non-deduced list requires its own independent deduction."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
namespace pre_test {
template<class... T> struct List {};
template<class... U, class V> int choose(List<V, U..., int>, List<U...>) {
  return 0;
}
int choose(...) { return 42; }
int run() {
  return choose(List<char, short, long, int>{}, List<short, long>{});
}
} // namespace pre_test
namespace full_test {
template<class... T> struct List {};
template<class... U, class V> int choose(List<V, U..., int>, List<U...>, V) {
  return 42;
}
int choose(...) { return 1; }
int run() {
  return choose(List<char, short, long, int>{}, List<short, long>{}, char{});
}
} // namespace full_test
int main() { return pre_test::run() == 42 && full_test::run() == 42 ? 42 : 1; }
