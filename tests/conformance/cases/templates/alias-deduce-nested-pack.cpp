/* cf-test
purpose = "Project repeated and nested occurrences of one pack element and require consistent deductions."
clauses = ["temp.alias", "temp.variadic", "temp.deduct.type"]
mode = "run"
result = 42
*/
namespace nested_test {
template<class... T> struct List {};
template<class... T> using Alias = List<List<T *, T>...>;
template<class... U> int choose(Alias<U...>) { return 40 + sizeof...(U); }
int run() { return choose(List<List<int *, int>, List<char *, char>>{}); }
} // namespace nested_test
namespace repeat_test {
template<class... T> struct List {};
template<class... T> using Alias = List<List<T *, T>...>;
template<class... U> int choose(Alias<U...>) { return 1; }
int choose(...) { return 42; }
int run() { return choose(List<List<int *, int>, List<char *, int>>{}); }
} // namespace repeat_test
namespace rewrap_test {
template<class... T> struct List {};
template<class... T> using Alias = List<List<T *, T>...>;
template<class... U> int choose(Alias<U *...>) { return 40 + sizeof...(U); }
int run() { return choose(List<List<int **, int *>, List<long **, long *>>{}); }
} // namespace rewrap_test
int main() {
  return nested_test::run() == 42 && repeat_test::run() == 42 &&
                 rewrap_test::run() == 42
             ? 42
             : 1;
}
