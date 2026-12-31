/* cf-test
purpose = "Let a dependent parameter enable argument-dependent lookup alongside a fixed local."
clauses = ["temp.dep.expr", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n = 42;
};
int get(int i, X x) { return i + x.n; }
} // namespace N
template<class T> int run(T arg, int n) {
  int v = 0;
  return get(v, arg);
}
int main() { return run(N::X{}, 0); }
