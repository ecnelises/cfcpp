/* cf-test
purpose = "Apply the outer constraint with the deduced callback type."
clauses = ["temp.deduct.call", "temp.constr.constr"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T>
  requires(sizeof(T) == 4)
int g(T (*p)(T)) {
  return p(41);
}
int main() { return g(f); }
