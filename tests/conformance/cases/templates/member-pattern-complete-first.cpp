/* cf-test
purpose = "Define a template with a complete elaborated result."
clauses = ["dcl.fct.def.general"]
mode = "run"
result = 42
*/
struct S {
  int n;
};
template<class T> struct S f(T x) { return {x}; }
int main() { return f(42).n; }
