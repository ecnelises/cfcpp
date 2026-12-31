/* cf-test
purpose = "End visibility when the block containing the aligned declaration closes."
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
  {
    alignas(T) int v = 42;
  }
  return v; // cf-fail
}
int main() { return f(X{}); }
