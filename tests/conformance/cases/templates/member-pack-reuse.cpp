/* cf-test
purpose = "Instantiate consecutive member templates without sharing their parameter names."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  template<class... V> int eval(V... v) {
    int a[] = {sum<(sizeof(U) + sizeof(V))...>()};
    return a[0];
  }
  template<class... W> int eval2(W... w) {
    return sum<(sizeof(U) + sizeof(w))...>();
  }
};
int main() {
  A<int, short> x;
  return x.eval(short(), 2) == 42 ? x.eval2(1, short()) : 0;
}
