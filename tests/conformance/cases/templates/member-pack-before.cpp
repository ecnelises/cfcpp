/* cf-test
purpose = "Preserve a previous member using the enclosing pack when a template follows."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class... Ts> int add(Ts... xs) { return (xs + ... + 30); }
template<class... U> struct A {
  int later(U... u) { return add((sizeof(u) * 2)...); }
  template<class... V> int eval(V... v) {
    int a[] = {sum<(sizeof(U) + sizeof(V))...>()};
    return a[0];
  }
};
int main() {
  A<int, short> x;
  return x.eval(short(), 2) == 42 ? x.later(1, 2) : 0;
}
