/* cf-test
purpose = "Use the switch init-statement binding in the default arm."
clauses = ["basic.scope.block", "stmt.switch"]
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
  int v = 42;
  switch (T v = t; 42) {
  default:
    return get(v);
  }
}
int main() { return run(N::X{}, 0); }
