/* cf-test
purpose = "A non-final expansion prevents deduction from the whole list, including later expansions and projected alias patterns."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
namespace simple_test {
template<class... T> struct List {};
template<class... U> int choose(List<U..., int>) { return 0; }
int choose(...) { return 42; }
int run() { return choose(List<char, int>{}); }
} // namespace simple_test
namespace shift_test {
template<class... T> struct List {};
template<class... T> using Alias = List<T *...>;
template<class... U> int choose(Alias<U..., int>) { return 0; }
int choose(...) { return 42; }
int run() { return choose(List<char *, int *>{}); }
} // namespace shift_test
namespace nontrailing_test {
template<class... T> struct List {};
template<class... U> int choose(List<U..., int, U...>) { return 0; }
int choose(...) { return 42; }
int run() { return choose(List<char, int, char>{}); }
} // namespace nontrailing_test
int main() {
  return simple_test::run() == 42 && shift_test::run() == 42 &&
                 nontrailing_test::run() == 42
             ? 42
             : 1;
}
