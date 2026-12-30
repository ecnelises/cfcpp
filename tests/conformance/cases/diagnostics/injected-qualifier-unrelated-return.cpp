/* cf-test
purpose = "Reject access from an unrelated free function return type."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  struct T {
    using U = int;
  };
};
A::T::U f() { return 42; } // cf-fail
int main() { return f(); }
