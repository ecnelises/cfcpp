/* cf-test
purpose = "Preserve a dependent local alias."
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
  using I = T;
  I n1 = t;
  return get(n1);
}
int main() { return run(N::X{}, 0); }
