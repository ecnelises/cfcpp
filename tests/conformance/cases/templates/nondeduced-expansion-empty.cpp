/* cf-test
purpose = "Allow empty packs inferred by default or from another parameter, even when the first list has only a suffix."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
namespace empty_test {
template<class... T> struct List {};
template<class... U> int choose(List<U..., int>) { return 42; }
int choose(...) { return 1; }
int run() { return choose(List<int>{}); }
} // namespace empty_test
namespace k0_test {
template<class... T> struct List {};
template<class... U> int choose(List<U *..., int *>, List<U...>) {
  return 42 + sizeof...(U);
}
int choose(...) { return 1; }
int run() { return choose(List<int *>{}, List<>{}); }
} // namespace k0_test
int main() { return empty_test::run() == 42 && k0_test::run() == 42 ? 42 : 1; }
