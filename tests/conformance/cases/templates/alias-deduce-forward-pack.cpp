/* cf-test
purpose = "Expand through another alias and collapse references before matching."
clauses = ["temp.alias", "temp.variadic", "temp.deduct.type"]
mode = "run"
result = 42
*/
namespace outer_test {
template<class... T> struct List {};
template<class... T> using Pairs = List<List<T, T>...>;
template<class... T> using Alias = Pairs<T *...>;
template<class... U> int choose(Alias<U...>) { return 40 + sizeof...(U); }
int run() { return choose(List<List<int *, int *>, List<char *, char *>>{}); }
} // namespace outer_test
namespace fixedref_test {
template<class... T> struct List {};
template<class... T> using Alias = List<T &&...>;
template<class... U> int choose(Alias<U &...>) { return 40 + sizeof...(U); }
int run() { return choose(List<int &, char &>{}); }
} // namespace fixedref_test
int main() {
  return outer_test::run() == 42 && fixedref_test::run() == 42 ? 42 : 1;
}
