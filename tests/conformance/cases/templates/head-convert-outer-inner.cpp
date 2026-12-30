/* cf-test
purpose = "Combine an enclosing type and a dependent inner parameter at application."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<class T, T V> struct X {
  static constexpr T value = V;
};
template<class U, template<class V, U> class T> int get() {
  return T<int, 42>::value;
}
int main() { return get<short, X>(); }
