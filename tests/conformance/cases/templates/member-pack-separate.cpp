/* cf-test
purpose = "Keep two expansion sites independent in an explicit argument list."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  template<class... V> int eval(V... v) {
    int a[] = {sum<sizeof(U)..., sizeof(V)...>()};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(short(), 2); }
