/* cf-test
purpose = "Substitute a pack obtained elsewhere or supplied explicitly, then require the entire argument to match."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
namespace long_test {
template<class... T> struct List {};
template<class... U> int choose(List<U *..., int *>, List<U...>) {
  return 39 + sizeof...(U);
}
int choose(...) { return 1; }
int run() {
  return choose(List<char *, long *, short *, int *>{},
                List<char, long, short>{});
}
} // namespace long_test
namespace known2_test {
template<class... T> struct List {};
template<class... U> int choose(List<U *..., int *>, List<U...>) { return 0; }
int choose(...) { return 42; }
int run() { return choose(List<char *, char *>{}, List<char>{}); }
} // namespace known2_test
namespace arg_test {
template<class... T> struct List {};
template<class... U> int choose(List<U..., int>) { return 40 + sizeof...(U); }
int run() { return choose<char, long>(List<char, long, int>{}); }
} // namespace arg_test
int main() {
  return long_test::run() == 42 && known2_test::run() == 42 &&
                 arg_test::run() == 42
             ? 42
             : 1;
}
