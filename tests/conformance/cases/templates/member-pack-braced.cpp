/* cf-test
purpose = "Use the same pack bindings in a braced member initializer."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class... T> int add(T... t) { return (t + ... + 30); }
template<class... U> struct A {
  int n;
  template<class... V> A(V... v) : n{add((sizeof(U) + sizeof(V))...)} {}
};
int main() { return A<int, short>{1, short()}.n; }
