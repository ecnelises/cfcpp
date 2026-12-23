/* cf-test
purpose = "An overload receives the correct secondary base of a template specialization."
clauses = ["temp.inst","conv.ptr","class.mi"]
mode = "run"
result = 42
*/
template <class T> struct A {
  int n;
};
struct Pad {
  int dummy;
};
template <class T> struct X : Pad, A<T> {};
int get(A<int> *a) { return a->n; }
int f(X<int> *x) { return get(x); }
int main() {
  X<int> x{{5}, {42}};
  return f(&x);
}
