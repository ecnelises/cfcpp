/* cf-test
purpose = "Let a pointer to a template parameter hide a fixed parameter."
clauses = ["basic.scope.block"]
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
  {
    T *n = &arg;
    return get(n);
  }
}
int main() { return run(N::X{}, 0); }
