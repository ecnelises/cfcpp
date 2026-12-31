/* cf-test
purpose = "Retain a local whose decltype names a dependent parameter."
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
template<class T> int run(T arg, int n) {
  decltype(arg) v = arg;
  return get(v);
}
int main() { return run(N::X{}, 0); }
