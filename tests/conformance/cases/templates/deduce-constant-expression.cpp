/* cf-test
purpose = "Preserve the type of a dependent expression in a placeholder argument after substitution."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<class, auto> struct S {
  static constexpr int v = 2;
};
template<class T> struct S<T, static_cast<T>(2)> {
  static constexpr int v = 40;
};
int main() { return S<unsigned, 2u>::v + S<unsigned, 2>::v; }
