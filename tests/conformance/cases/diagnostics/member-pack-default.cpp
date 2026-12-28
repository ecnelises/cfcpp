/* cf-test
purpose = "A width mismatch in a default argument removes the only candidate."
clauses = ["temp.variadic", "temp.mem", "temp.param"]
mode = "diagnose"
code = "E.overload.none"
*/
template<int... Ns> constexpr int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  template<class... V, int N = sum<(sizeof(U) + sizeof(V))...>()>
  int eval(V... v) {
    int a[] = {N};
    return a[0];
  }
};
int main() {
  return A<int, short>{}.eval(1); // cf-fail
}
