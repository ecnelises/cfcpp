/* cf-test
purpose = "Reject a member pointer which would strengthen an explicitly throwing defaulted equality."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct X {
  int a;
  bool operator==(const X &) const noexcept(false) = default;
};
int main() {
  using F = bool (X::*)(const X &) const noexcept;
  F f = &X::operator==; // cf-fail
  return 42;
}
