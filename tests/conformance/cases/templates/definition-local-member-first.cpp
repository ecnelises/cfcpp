/* cf-test
purpose = "Preserve a member pointer before a scalar declarator."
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
  int T::*v = &T::n, i = 0;
  return get(v);
}
int main() { return run(N::X{}, 0); }
