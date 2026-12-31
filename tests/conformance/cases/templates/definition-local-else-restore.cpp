/* cf-test
purpose = "Restore an outer binding after both branches."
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
  if (int v = 42; false) {
  } else {
    (void)v;
  }
  return get(v);
}
int main() { return run(N::X{}, 0); }
