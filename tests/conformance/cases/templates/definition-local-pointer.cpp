/* cf-test
purpose = "Keep a pointer to a dependent object type dependent."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n = 42;
};
int get(X *p) { return p->n; }
} // namespace N
template<class T> int run(T arg, int n) {
  T *v = &arg;
  return get(v);
}
int main() { return run(N::X{}, 0); }
