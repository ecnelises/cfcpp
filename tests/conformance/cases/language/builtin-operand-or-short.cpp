/* cf-test
purpose = "Do not evaluate the right operand of a selected true disjunction."
clauses = ["over.match.oper", "expr.log.or"]
mode = "run"
result = 42
*/
int calls;
bool next() {
  ++calls;
  return false;
}
struct D {};
int operator||(D, long) { return 0; }
struct X {
  operator D() const { return {}; }
  explicit operator bool() const { return true; }
};
int main() {
  bool x = X{} || next();
  return x && calls == 0 ? 42 : 0;
}
