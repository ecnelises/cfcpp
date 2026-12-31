/* cf-test
purpose = "Use a dependent decltype operand to determine alignment."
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
  alignas(decltype(param)) int v = 42;
  return v;
}
int main() { return f(X{}); }
