/* cf-test
purpose = "The member branch still requires a matching method."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.definition"
*/
namespace L {
struct A {};
namespace B {
class X {
  friend int A::f(int); // cf-fail
};
} // namespace B
} // namespace L
int main() { return 42; }
