/* cf-test
purpose = "Restore the outer object after a condition variable."
clauses = ["basic.scope.block"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n = 42;
};
int get(X x) { return x.n; }
} // namespace N
template<class T> int run(T arg, int n) {
  T v = arg;
  if (int v = 42) {
    (void)v;
  }
  return get(v);
}
int main() { return run(N::X{}, 0); }
