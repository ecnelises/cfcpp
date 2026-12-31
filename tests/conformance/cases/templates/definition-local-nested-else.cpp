/* cf-test
purpose = "Match else clauses across unbraced selections."
clauses = ["basic.scope.block", "stmt.if"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n = 42;
};
int get(X x) { return x.n; }
} // namespace N
template<class T> int run(T t, int n) {
  T v = t;
  if (int v = 42; true)
    if (v) {
    } else {
    }
  else {
  }
  return get(v);
}
int main() { return run(N::X{}, 0); }
