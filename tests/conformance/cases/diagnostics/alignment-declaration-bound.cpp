/* cf-test
purpose = "Check an array bound after a dependent alignment-specifier."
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
  alignas(T) int v[badname]; // cf-fail
  return 42;
}
int main() { return f(X{}); }
