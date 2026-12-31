/* cf-test
purpose = "Hide a fixed parameter with a deduced dependent local."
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
  {
    auto n = arg;
    return get(n);
  }
}
int main() { return run(N::X{}, 0); }
