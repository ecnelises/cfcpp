/* cf-test
purpose = "Recognize a static local declaration after an alignment-specifier."
clauses = ["dcl.align"]
mode = "run"
result = 42
*/
struct X {
  using Type = int;
  static constexpr int width = 8;
  int n;
};
template<class T> int f(T param) {
  alignas(T) static int v = 42;
  return v;
}
int main() { return f(X{}); }
