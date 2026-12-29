/* cf-test
purpose = "Deny access to a private member of an enclosing base."
clauses = ["class.access.nest"]
mode = "diagnose"
code = "E.member.access"
*/
class P {
  int n;
};
struct A : P {
  struct B {
    decltype(n) x; // cf-fail
  };
};
int main() {
  using X = A::B;
  return X{42}.x;
}
