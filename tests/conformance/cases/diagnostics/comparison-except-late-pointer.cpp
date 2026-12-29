/* cf-test
purpose = "A comparison first declared without noexcept cannot later bind to a non-throwing member pointer."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct X {
  int a;
  bool operator==(const X &) const;
};
bool X::operator==(const X &) const = default;
int main() {
  using F = bool (X::*)(const X &) const noexcept;
  F f = &X::operator==; // cf-fail
  return 42;
}
