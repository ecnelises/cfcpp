/* cf-test
purpose = "Drop both const and volatile from the value parameter type."
clauses = ["dcl.fct", "temp.deduct.call"]
mode = "run"
result = 42
*/
int identity(int n) { return n + 1; }
int f(int n) { return n + 1; }
int f(char);
template<class T> int g(T (*p)(const T volatile)) {
  int x = 41;
  return p(41);
}
int main() { return g(f); }
