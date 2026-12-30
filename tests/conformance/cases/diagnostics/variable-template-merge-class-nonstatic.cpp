/* cf-test
purpose = "A variable template declared as a class member must be static."
clauses = ["class.static.data", "temp.mem"]
mode = "diagnose"
code = "E.member.definition"
*/
struct X {
  template<class T> T v; // cf-fail
};
int main() { return 42; }
