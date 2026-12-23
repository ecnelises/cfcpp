/* cf-test
purpose = "A nested template-id does not split the default argument"
clauses = ["temp.inst","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
template <class X, class Y> struct K {
  static constexpr int n = sizeof(X) + sizeof(Y);
};
template <class T> constexpr int f(T v, int n = K<T, char>::n, int k = 1) {
  return v + n + k;
}
int main() { return f(36); }
