/* cf-test
purpose = "Find a static member variable template through its derived class."
clauses = ["temp.names", "expr.ref", "temp.static"]
mode = "run"
result = 42
*/
struct Base {
  template<int N> static constexpr int v = N;
};
struct D : Base {};
int main() {
  D d;
  return d.template v<42>;
}
