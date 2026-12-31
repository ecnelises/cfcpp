/* cf-test
purpose = "Substitution cannot make a dependent decltype operand nondependent."
clauses = ["temp.dep.type", "temp.res"]
mode = "diagnose"
code = "E.template.typename"
*/
template <class T> struct Holder {
  using type = int;
};
template <class T> constexpr bool valid = sizeof(T) == sizeof(int);
template <class T> int f(T x) {
  static_assert(valid<Holder<decltype(x)>::type>); // cf-fail
  return 42;
}
int main() { return f(42); }
