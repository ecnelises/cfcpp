/* cf-test
purpose = "Defer a pointer whose class is a template parameter."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n = 42;
};
int get(int X::*p) { return X{}.*p; }
} // namespace N
template<class T> int run(T arg, int n) {
  int T::*v = &T::n;
  return get(v);
}
int main() { return run(N::X{}, 0); }
