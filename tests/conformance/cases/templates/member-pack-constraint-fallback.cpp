/* cf-test
purpose = "Unequal packs cause substitution failure in a trailing constraint."
clauses = ["temp.variadic", "temp.mem", "temp.constr"]
mode = "run"
result = 42
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  int eval(...) { return 42; }
  template<class... V>
  int eval(V... v)
    requires(((sizeof(U) + sizeof(V)) != 7) && ...)
  {
    int a[] = {sum<(sizeof(U) + sizeof(V))...>()};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(2); }
