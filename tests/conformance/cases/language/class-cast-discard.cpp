/* cf-test
purpose = "Destroy the temporary of a discarded cast at the end of the full-expression"
clauses = ["expr.static.cast", "expr.type.conv", "dcl.init"]
mode = "run"
result = 42
*/
int count = 0;
struct X {
  X() {}
  X(const X &) { count += 40; }
  ~X() { ++count; }
};
int main() {
  {
    X x;
    static_cast<X>(x);
    if (count != 41)
      return 0;
  }
  return count;
}
