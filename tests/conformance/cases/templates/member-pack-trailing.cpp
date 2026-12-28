/* cf-test
purpose = "Retain the enclosing pack for a trailing constraint on a member template."
clauses = ["temp.variadic", "temp.mem", "temp.constr"]
mode = "run"
result = 42
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  template<class... V>
  int eval(V... v)
    requires(((sizeof(U) + sizeof(V)) == 6) && ...)
  {
    int a[] = {sum<(sizeof(U) + sizeof(V))...>()};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(short(), 2); }
