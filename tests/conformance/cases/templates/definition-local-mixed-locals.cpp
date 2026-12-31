/* cf-test
purpose = "Allow a dependent local to contribute associated namespaces."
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
  int i = 0;
  T v = arg;
  return get(i, v);
}
int main() { return run(N::X{}, 0); }
