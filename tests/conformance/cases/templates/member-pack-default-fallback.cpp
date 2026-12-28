/* cf-test
purpose = "Mismatched packs in a dependent default leave an ellipsis overload viable."
clauses = ["temp.variadic", "temp.mem", "temp.param"]
mode = "run"
result = 42
*/
template<int... Ns> constexpr int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  int eval(...) { return 42; }
  template<class... V, int N = sum<(sizeof(U) + sizeof(V))...>()>
  int eval(V... v) {
    int a[] = {N};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(1); }
