/* cf-test
purpose = "Check an unresolved non-dependent call in an alignment operand."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct X {
  using Type = int;
  static constexpr int width = 8;
  int n;
};
template<class T> int f(T param) {
  alignas(missing(0)) int v = 42; // cf-fail
  return v;
}
int main() { return f(X{}); }
