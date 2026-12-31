/* cf-test
purpose = "Check an unknown alignment operand."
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
  alignas(missing) int v = 42; // cf-fail
  return v;
}
int main() { return f(X{}); }
