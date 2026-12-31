/* cf-test
purpose = "Check unqualified names in an initializer after an alignment-specifier."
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
  alignas(T) int v = missing(0); // cf-fail
  return v;
}
int main() { return f(X{}); }
