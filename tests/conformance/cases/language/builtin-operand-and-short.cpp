/* cf-test
purpose = "Do not evaluate the right operand of a selected false conjunction."
clauses = ["over.match.oper", "expr.log.and"]
mode = "run"
result = 42
*/
int calls;
bool next() {
  ++calls;
  return true;
}
struct D {};
int operator&&(D, long) { return 0; }
struct X {
  operator D() const { return {}; }
  explicit operator bool() const { return false; }
};
int main() {
  bool x = X{} && next();
  return !x && calls == 0 ? 42 : 0;
}
