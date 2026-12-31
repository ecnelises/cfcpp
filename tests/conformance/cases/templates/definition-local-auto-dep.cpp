/* cf-test
purpose = "Deduce an associated class from a dependent initializer."
clauses = ["temp.res", "dcl.spec.auto"]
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
  auto v = arg;
  return get(v);
}
int main() { return run(N::X{}, 0); }
