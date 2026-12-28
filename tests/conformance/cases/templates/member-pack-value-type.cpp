/* cf-test
purpose = "Use enclosing integer arguments with deduced member template types."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<int... U> struct A {
  template<class... V> int eval(V... v) {
    int a[] = {sum<(U + sizeof(V))...>()};
    return a[0];
  }
};
int main() { return A<2, 4>{}.eval(short(), 2); }
