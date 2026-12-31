/* cf-test
purpose = "Keep a function pointer with a dependent parameter type dependent."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n = 42;
};
int get(int (*p)(X)) { return p(X{}); }
} // namespace N
template<class T> int run(T arg, int n) {
  int (*v)(T) = +[](T x) { return x.n; };
  return get(v);
}
int main() { return run(N::X{}, 0); }
