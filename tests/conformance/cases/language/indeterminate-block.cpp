/* cf-test
purpose = "Keep parameter annotations on first declarations at block scope."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int f(int n [[indeterminate]] = 42);
  return f();
}
int f(int x) { return x; }
