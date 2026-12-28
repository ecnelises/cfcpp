/* cf-test
purpose = "Match two integer packs before substituting a default constant."
clauses = ["temp.variadic", "temp.mem", "temp.param"]
mode = "run"
result = 42
*/
template<int... Ns> constexpr int sum() { return (Ns + ... + 30); }
template<int... U> struct A {
  template<int... V, int N = sum<(U + V)...>()> int eval() {
    int a[] = {N};
    return a[0];
  }
};
int main() { return A<6, 1>{}.eval<3, 2>(); }
