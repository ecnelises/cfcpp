/* cf-test
purpose = "Allow a dependent declaration to shadow a fixed local."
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
  int v = 1;
  {
    T v = arg;
    return get(v);
  }
}
int main() { return run(N::X{}, 0); }
