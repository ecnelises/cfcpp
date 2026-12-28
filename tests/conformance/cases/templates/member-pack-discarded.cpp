/* cf-test
purpose = "Leave the body of a discarded candidate uninstantiated despite mismatched packs."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  int eval(int) { return 42; }
  template<class... V> int eval(V... v) {
    int a[] = {sum<(sizeof(U) + sizeof(V))...>()};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(1); }
