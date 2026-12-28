/* cf-test
purpose = "Deduce a transformed pack from the return type of a function address."
clauses = ["temp.alias", "temp.variadic", "temp.deduct.type", "temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template<class... T> struct List {};
template<class... T> using Alias = List<T *...>;
template<class... U> Alias<U...> make() { return {}; }
int main() {
  List<int *, char *> (*f)() = make;
  f();
  return 42;
}
