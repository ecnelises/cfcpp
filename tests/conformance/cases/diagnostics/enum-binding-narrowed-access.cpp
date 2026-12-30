/* cf-test
purpose = "Reject a private definition following a public declaration."
clauses = ["dcl.enum", "class.access.spec"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
public:
  enum E : int;

private:
  enum E : int { v = 42 }; // cf-fail
};
int main() { return 42; }
