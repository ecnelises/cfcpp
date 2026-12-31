/* cf-test
purpose = "Hide a fixed parameter with a dependent local."
clauses = ["basic.scope.block", "temp.dep.expr"]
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
  {
    T n = arg;
    return get(n);
  }
}
int main() { return run(N::X{}, 0); }
