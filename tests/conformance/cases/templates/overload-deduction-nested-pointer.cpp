/* cf-test
purpose = "Ignore pointer cv inside a nested callback declarator."
clauses = ["dcl.fct", "temp.deduct.type"]
mode = "run"
result = 42
*/
int identity(int n) { return n + 1; }
int f(int (*n)(int)) { return n(41); }
void f();
template<class T> int g(T (*p)(int (*const)(T))) {
  int x = 41;
  return p(identity);
}
int main() { return g(f); }
