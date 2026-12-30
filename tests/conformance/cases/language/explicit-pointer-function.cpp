/* cf-test
purpose = "Invoke the recovered function pointer after functional conversions in both directions."
clauses = ["expr.cast", "expr.type.conv", "expr.reinterpret.cast"]
mode = "run"
result = 42
*/
int f() { return 42; }
int main() {
  using Word = unsigned long long;
  using Ptr = int (*)();
  return Ptr(Word(f))();
}
