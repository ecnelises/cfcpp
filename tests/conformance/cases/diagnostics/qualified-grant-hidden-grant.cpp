/* cf-test
purpose = "Check the final nested type in a qualified friend declaration."
clauses = ["class.access", "class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
class Outer {
  struct Inner {
    Inner();
  };
};
struct B {
  friend Outer::Inner::Inner(); // cf-fail
};
int main() { return 42; }
