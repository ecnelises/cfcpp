/* cf-test
purpose = "Track an aligned deduced local in the qualifier of a nested type."
clauses = ["dcl.align", "temp.dep.type"]
mode = "run"
result = 42
*/
struct X {
  using Type = int;
  static constexpr int width = 8;
  int n;
};
template<class T> int f(T param) {
  alignas(T) auto val = param;
  typename decltype(val)::Type k = 42;
  return k;
}
int main() { return f(X{}); }
