/* cf-test
purpose = "Evaluate a free function using a pointer to a forward declaration."
clauses = ["temp.inst", "expr.sizeof"]
mode = "run"
result = 42
*/
struct X;
template<class T> constexpr int f(int n) { return sizeof(T *) + 34; }
int test() {
  constexpr int v = f<X>(2);
  static_assert(v == 42);
  return v;
}
struct X {
  int v;
};
int main() { return test(); }
