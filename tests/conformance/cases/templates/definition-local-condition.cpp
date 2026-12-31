/* cf-test
purpose = "Use the dependent condition variable in an unbraced branch."
clauses = ["basic.scope.block", "stmt.if"]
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
  if (T n = t)
    return get(n);
  return 0;
}
int main() { return run(N::X{}, 0); }
