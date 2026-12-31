/* cf-test
purpose = "Capture a local declared with dependent alignment."
clauses = ["temp.res"]
mode = "run"
result = 42
*/
struct X {
  using Type = int;
  static constexpr int width = 8;
  int n;
};
template<class T> int f(T param) {
  alignas(T) int v = 42;
  return [v] { return v; }();
}
int main() { return f(X{}); }
