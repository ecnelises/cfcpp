/* cf-test
purpose = "Resolve a dependent static constant as the requested alignment."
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
  alignas(T::width) int v = 42;
  return v;
}
int main() { return f(X{}); }
