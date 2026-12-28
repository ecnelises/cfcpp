/* cf-test
purpose = "Deduce a common type across a constant argument pack and reject conflicting elements."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<auto... N> struct X {
  static constexpr int v = 2;
};
template<class T, T... N> struct X<N...> {
  static constexpr int v = 40;
};
int main() { return X<1, 2>::v + X<1, 2u>::v; }
