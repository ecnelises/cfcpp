/* cf-test
purpose = "Return a pointer to the type declared in the function signature."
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
  return f(&s)->n;
}
