/* cf-test
purpose = "Keep a nondependent decltype operand in a nested template argument."
clauses = ["temp.dep.type", "temp.res"]
mode = "run"
result = 42
*/
template <class T> struct Holder {
  using type = int;
};
template <class T> constexpr bool valid = sizeof(T) == sizeof(int);
template <class T> int f(int x) {
  static_assert(valid<Holder<decltype(x + 0)>::type>);
  return 42;
}
int main() { return f<int>(1); }
