/* cf-test
purpose = "Use the declaring class pack in a member template head constraint."
clauses = ["temp.variadic", "temp.mem", "temp.constr"]
mode = "run"
result = 42
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  template<class... V>
    requires(((sizeof(U) + sizeof(V)) == 6) && ...)
  int eval(V... v) {
    int a[] = {sum<(sizeof(U) + sizeof(V))...>()};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(short(), 2); }
