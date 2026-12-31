/* cf-test
purpose = "Resolve a nested type in the alignment-specifier."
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
  alignas(typename T::Type) int v = 42;
  return v;
}
int main() { return f(X{}); }
