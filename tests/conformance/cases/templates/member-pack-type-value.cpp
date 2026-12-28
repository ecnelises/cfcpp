/* cf-test
purpose = "Use the types of an enclosing class with explicit constant pack arguments."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  template<int... V> int eval() {
    int a[] = {sum<(sizeof(U) + V)...>()};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval<2, 4>(); }
