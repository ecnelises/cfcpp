/* cf-test
purpose = "Keep the argument of a function template result type dependent."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct A {
  T n;
};
template<class T> struct A<T> *g(A<T> &x) { return &x; }
int main() {
  A<int> s{42};
  return g(s)->n;
}
