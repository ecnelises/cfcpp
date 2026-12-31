/* cf-test
purpose = "Resolve alignment inside a generic lambda."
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
  return [](auto q) {
    alignas(decltype(q)) int v = 42;
    return v;
  }(param);
}
int main() { return f(X{}); }
