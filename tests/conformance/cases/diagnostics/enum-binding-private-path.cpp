/* cf-test
purpose = "Enforce a private inheritance path on a public enumerator."
clauses = ["class.access", "class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
public:
  enum E { v = 42 };
};
struct B : private A {};
int main() { return B::v; } // cf-fail
