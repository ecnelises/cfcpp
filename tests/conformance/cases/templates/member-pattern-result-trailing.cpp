/* cf-test
purpose = "Use a trailing pointer result to introduce the class."
clauses = ["dcl.fct.def.general"]
mode = "run"
result = 42
*/
template<class T> auto f(T *p) -> struct S * { return p; }
struct S {
  int n;
};
int main() {
  S s{42};
  return f(&s)->n;
}
