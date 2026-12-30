/* cf-test
purpose = "Match a fixed const value parameter to a function taking int."
clauses = ["dcl.fct", "temp.deduct.type"]
mode = "run"
result = 42
*/
int identity(int n) { return n + 1; }
int f(int n) { return n + 1; }
char f(char);
template<class T> int g(T (*p)(const int)) {
  int x = 41;
  return p(41);
}
int main() { return g(f); }
