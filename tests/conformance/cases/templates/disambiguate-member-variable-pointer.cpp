/* cf-test
purpose = "Read a member variable template through a dependent pointer."
clauses = ["temp.names", "expr.ref", "temp.static"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static constexpr int v = sizeof(T) + 38;
};
template<class T> int read(T *p) { return p->template v<int>; }
int main() {
  X x;
  return read(&x);
}
