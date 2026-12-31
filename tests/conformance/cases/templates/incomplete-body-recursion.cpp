/* cf-test
purpose = "Preserve a recursive specialization that refers to its own declaration."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct X;
template<class T> constexpr int f(int n) { return n == 0 ? 42 : f<T>(n - 1); }
int test() {
  constexpr int v = f<X>(2);
  static_assert(v == 42);
  return v;
}
struct X {
  int v;
};
int main() { return test(); }
