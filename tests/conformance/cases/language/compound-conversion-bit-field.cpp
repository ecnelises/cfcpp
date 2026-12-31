/* cf-test
purpose = "Allow a bit-field destination and a user-defined right operand conversion."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct R {
  operator int() const { return 2; }
};
struct S {
  unsigned v : 6;
};
int main() {
  S s{40};
  s.v |= R{};
  return s.v;
}
