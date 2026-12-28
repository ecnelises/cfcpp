/* cf-test
purpose = "Read a known member variable template without the disambiguator."
clauses = ["temp.names", "expr.ref", "temp.static"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static constexpr int v = 42;
};
int main() {
  X x;
  return x.v<int>;
}
