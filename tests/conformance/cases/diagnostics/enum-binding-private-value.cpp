/* cf-test
purpose = "Keep an out-of-class enumerator private to its original class."
clauses = ["dcl.enum", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  enum E : int;
};
enum A::E : int { v = 42 };
int main() { return A::v; } // cf-fail
