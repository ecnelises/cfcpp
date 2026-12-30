/* cf-test
purpose = "Ignore a trailing const on a by-value callback parameter."
clauses = ["dcl.fct", "temp.deduct.call"]
mode = "run"
result = 42
*/
int identity(int n) { return n + 1; }
int f(int n) { return n + 1; }
int f(char);
template<class T> int g(T (*p)(T const)) {
  int x = 41;
  return p(41);
}
int main() { return g(f); }
