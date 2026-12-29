/* cf-test
purpose = "An explicit argument can refer to the class in a result type."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct S *f(T v) { return v; }
struct S {
  int n;
};
int main() {
  S s{42};
  return f<S *>(&s)->n;
}
