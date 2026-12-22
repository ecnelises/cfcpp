/* cf-test
purpose = "An uninitializable const class member causes deletion of the containing default constructor"
clauses = ["dcl.init","class.default.ctor"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
struct Member {
  int n;
};
struct X {
  const Member x;
};
int main() {
  X x; // cf-fail
}
