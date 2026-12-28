/* cf-test
purpose = "Expand a class pack together with the values of a member function parameter pack."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class... Ts> int add(Ts... xs) { return (xs + ... + 30); }
template<class... U> struct A {
  template<class... V> int eval(V... v) {
    int a[] = {add((sizeof(U) + v)...)};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(2, 4); }
