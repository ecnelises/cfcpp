/* cf-test
purpose = "Complete a declared result type before defining the function."
clauses = ["dcl.fct.def.general"]
mode = "run"
result = 42
*/
template<class T> struct S f(T);
struct S {
  int n;
};
template<class T> S f(T x) { return {x}; }
int main() { return f(42).n; }
