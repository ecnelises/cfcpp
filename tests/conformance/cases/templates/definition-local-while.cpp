/* cf-test
purpose = "Use a dependent condition declaration inside the loop."
clauses = ["basic.scope.block", "stmt.while"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n = 42;
  operator bool() const { return true; }
};
int get(X x) { return x.n; }
} // namespace N
template<class T> int run(T t, int n) {
  int v = 0;
  while (T v = t)
    return get(v);
  return 0;
}
int main() { return run(N::X{}, 0); }
