/* cf-test
purpose = "Keep base expansions independent from an expansion in a member template."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class T> struct Base {};
template<class... U> struct A : Base<U>... {
  template<class... V> int eval(V... v) {
    int a[] = {sum<(sizeof(U) + sizeof(V))...>()};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(short(), 2); }
