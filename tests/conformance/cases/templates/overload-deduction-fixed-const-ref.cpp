/* cf-test
purpose = "Retain const on a fixed reference target."
clauses = ["dcl.fct", "temp.deduct.type"]
mode = "run"
result = 42
*/
int identity(int n) { return n + 1; }
int f(const int &n) { return n + 1; }
char f(int &);
template<class T> int g(T (*p)(const int &)) {
  int x = 41;
  return p(x);
}
int main() { return g(f); }
