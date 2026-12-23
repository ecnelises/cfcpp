/* cf-test
purpose = "Preserve a function declaration after expanding an empty parameter type pack."
clauses = ["temp.variadic","dcl.ambig.res"]
mode = "run"
result = 42
*/
int value();
template <class... A> int f() {
  int value(A...);
  return value();
}
int value() { return 42; }
int main() { return f<>(); }
