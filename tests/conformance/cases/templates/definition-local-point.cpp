/* cf-test
purpose = "Keep the outer binding in the first initializer of a declaration list."
clauses = ["basic.scope.block", "basic.scope.pdecl"]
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
  T v = t;
  {
    int z = get(v), v = 0;
    return z;
  }
}
int main() { return run(N::X{}, 0); }
