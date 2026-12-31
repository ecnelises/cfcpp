/* cf-test
purpose = "Keep the for-init binding through the loop body."
clauses = ["basic.scope.block", "stmt.for"]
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
  int v = 1;
  for (T v = t;;) {
    return get(v);
  }
  return 0;
}
int main() { return run(N::X{}, 0); }
