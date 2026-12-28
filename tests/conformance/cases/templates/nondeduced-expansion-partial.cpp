/* cf-test
purpose = "Check a nested non-deduced list after binding the pack in a later partial specialization argument."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
namespace partial_test {
template<class... T> struct List {};
template<class... T> struct Alt {};
template<class... U> struct Info {
  static constexpr int n = 1;
};
template<class... U> struct Info<List<U..., int>, Alt<U...>> {
  static constexpr int n = 40 + sizeof...(U);
};
int run() { return Info<List<char, long, int>, Alt<char, long>>::n; }
} // namespace partial_test
namespace partbad_test {
template<class... T> struct List {};
template<class... T> struct Alt {};
template<class... U> struct Info {
  static constexpr int n = 42;
};
template<class... U> struct Info<List<U..., int>, Alt<U...>> {
  static constexpr int n = 0;
};
int run() { return Info<List<char, long, int>, Alt<char, short>>::n; }
} // namespace partbad_test
int main() {
  return partial_test::run() == 42 && partbad_test::run() == 42 ? 42 : 1;
}
