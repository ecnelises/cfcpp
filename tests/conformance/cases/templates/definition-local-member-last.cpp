/* cf-test
purpose = "Distinguish a member pointer after a scalar declarator."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n = 42;
};
int get(X x) { return x.n; }
int get(int i, X x) { return i + x.n; }
int get(X *x) { return x->n; }
int get(int X::*p) { return X{}.*p; }
int get(int (*f)(X)) { return f(X{}); }
int get(X (&v)[1]) { return v[0].n; }
} // namespace N
template<class T> int run(T arg, int n) {
  int i = 0, T::*v = &T::n;
  return get(v);
}
int main() { return run(N::X{}, 0); }
