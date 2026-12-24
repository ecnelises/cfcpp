/* cf-test
purpose = "Discard the uninitialized byte produced by a conditional expression."
clauses = ["basic.indet", "expr.cond"]
mode = "run"
result = 42
*/
int f(bool b) {
  unsigned char x;
  (void)(b ? static_cast<unsigned char>(x) : x);
  return 42;
}
int main() { return f(true); }
