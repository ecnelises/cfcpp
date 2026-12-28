/* cf-test
purpose = "Expand the inner argument list independently of both packs in the fold."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... Ns> constexpr int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  template<class... V> int eval(V... v) {
    int a[] = {((sizeof(U) + sizeof(V) + sum<sizeof(U)...>() - 36) + ... + 30)};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(short(), 2); }
