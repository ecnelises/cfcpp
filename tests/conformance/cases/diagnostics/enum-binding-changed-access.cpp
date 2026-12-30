/* cf-test
purpose = "Reject a public definition following a private declaration."
clauses = ["dcl.enum", "class.access.spec"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  enum E : int;

public:
  enum E : int { v = 42 }; // cf-fail
};
int main() { return A::v; }
