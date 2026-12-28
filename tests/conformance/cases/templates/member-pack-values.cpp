/* cf-test
purpose = "Combine two constant packs in a member template-id."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<int... U> struct A {
  template<int... V> int eval() {
    int a[] = {sum<(U + V)...>()};
    return a[0];
  }
};
int main() { return A<1, 2>{}.eval<3, 6>(); }
