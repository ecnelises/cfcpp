/* cf-test
purpose = "Use the init-statement binding in a constexpr selection."
clauses = ["basic.scope.block", "stmt.if"]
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
  if constexpr (T n = t; true)
    return get(n);
  return 0;
}
int main() { return run(N::X{}, 0); }
