/* cf-test
purpose = "Expand the class parameter list for deduction and retain both sets of function arguments."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class... Ts> int add(Ts... xs) { return (xs + ... + 30); }
template<class... U> struct A {
  template<class... V> int eval(U... u, V... v) {
    int a[] = {add((sizeof(u) + sizeof(v))...)};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(1, short(), short(), 2); }
