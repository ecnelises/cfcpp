/* cf-test
purpose = "Obtain associated namespaces for an element of a dependent array."
clauses = ["temp.dep.expr", "basic.lookup.argdep"]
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
  T w[1] = {arg};
  return get(w[0]);
}
int main() { return run(N::X{}, 0); }
