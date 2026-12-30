/* cf-test
purpose = "Reject a private alias even if its underlying type is public."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct P {
  static constexpr int k = 42;
};
class O {
  using A = P;
};
int main() { return O::A::k; } // cf-fail
