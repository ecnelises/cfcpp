/* cf-test
purpose = "Resolve a type through a template-id containing decltype of a fixed local."
clauses = ["temp.dep.type", "temp.res"]
mode = "run"
result = 42
*/
template <class T> struct Holder {
  using type = int;
};
template <class T> constexpr bool valid = sizeof(T) == sizeof(int);
template <class T> int f() {
  int x = 3;
  static_assert(valid<Holder<decltype(x)>::type>);
  return 42;
}
int main() { return f<void>(); }
