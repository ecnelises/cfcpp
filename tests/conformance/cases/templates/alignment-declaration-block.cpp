/* cf-test
purpose = "Use an aligned local within a nested block."
clauses = ["temp.res", "dcl.align"]
mode = "run"
result = 42
*/
struct X {
  using Type = int;
  static constexpr int width = 8;
  int n;
};
template<class T> int f(T param) {
  {
    alignas(T) int v = 42;
    return v;
  }
}
int main() { return f(X{}); }
