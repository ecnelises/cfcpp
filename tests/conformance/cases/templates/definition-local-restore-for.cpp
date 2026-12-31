/* cf-test
purpose = "Restore the outer object after a for-init variable."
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
  for (int v = 1; v < 2; ++v) {
  }
  return get(v);
}
int main() { return run(N::X{}, 0); }
