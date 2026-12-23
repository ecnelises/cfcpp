/* cf-test
purpose = "An inaccessible base member hides an accessible outer variable."
clauses = ["class.member.lookup", "basic.lookup.unqual", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
int value;
class Base {
  int value;
};
struct D : Base {
  int read() { return value; } // cf-fail
};
