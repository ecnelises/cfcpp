/* cf-test
purpose = "Bind a dependent template qualifier before looking up its Boolean member"
clauses = ["temp.constr.decl","temp.names"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Rule {
  static constexpr bool value = sizeof(T) > 1;
};
template <class U>
  requires Rule<U>::value
constexpr int f(U) {
  return 42;
}
int main() { return f(0); }
