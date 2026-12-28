/* cf-test
purpose = "Expand enclosing types and function parameters in a local initializer."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class... Ts> int add(Ts... xs) { return (xs + ... + 30); }
template<class... U> struct A {
  template<class... V> int eval(V... v) {
    int a[] = {add((sizeof(U) + sizeof(v))...)};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(short(), 2); }
