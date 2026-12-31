/* cf-test
purpose = "Defer placeholder deduction from a parenthesized dependent argument."
clauses = ["temp.res"]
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
  auto v = (t);
  return get(v);
}
int main() { return run(N::X{}, 0); }
