/* cf-test
purpose = "Select a partial specialization of a static member variable template."
clauses = ["temp.names", "expr.ref", "temp.static"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static constexpr int v = 1;
  template<class T> static constexpr int v<T *> = 42;
};
int main() {
  X x;
  return x.template v<int *>;
}
