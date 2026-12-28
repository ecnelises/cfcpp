/* cf-test
purpose = "Reject mixed boolean and integer deductions of a repeated placeholder argument."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<auto, auto> struct S {
  static constexpr int v = 2;
};
template<auto N> struct S<N, N> {
  static constexpr int v = 40;
};
int main() { return S<1, 1>::v + S<true, 1>::v; }
