/* cf-test
purpose = "Resolve the dependent element of a range-based for."
clauses = ["basic.scope.block", "stmt.ranged"]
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
  T a[] = {t};
  for (T n : a)
    return get(n);
  return 0;
}
int main() { return run(N::X{}, 0); }
