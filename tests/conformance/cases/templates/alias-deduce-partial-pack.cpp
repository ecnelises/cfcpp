/* cf-test
purpose = "Deduce transformed packs when selecting class and variable template partial specializations."
clauses = ["temp.alias", "temp.variadic", "temp.deduct.type", "temp.spec.partial.match"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.alias", "temp.variadic", "temp.deduct.type", "temp.class.spec.match"]
*/
namespace part_test {
template<class... T> struct List {};
template<class... T> using Alias = List<T *...>;
template<class A> struct Count {
  static constexpr int n = -1;
};
template<class... U> struct Count<Alias<U...>> {
  static constexpr int n = sizeof...(U);
};
int run() { return 40 + Count<List<int *, double *>>::n; }
} // namespace part_test
namespace variable_test {
template<class... T> struct List {};
template<class... T> using Alias = List<T *...>;
template<class A> constexpr int n = 0;
template<class... U> constexpr int n<Alias<U...>> = sizeof...(U);
int run() { return 40 + n<List<int *, double *>>; }
} // namespace variable_test
int main() {
  return part_test::run() == 42 && variable_test::run() == 42 ? 42 : 1;
}
