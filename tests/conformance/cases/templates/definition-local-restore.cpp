/* cf-test
purpose = "Restore an outer dependent object at block exit."
clauses = ["basic.scope.block"]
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
  T v = arg;
  {
    int v = 42;
  }
  return get(v);
}
int main() { return run(N::X{}, 0); }
