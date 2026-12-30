/* cf-test
purpose = "Reject inheritance from an inaccessible nested class."
clauses = ["basic.scope.class"]
mode = "diagnose"
code = "E.member.access"
*/
class Outer {
  struct B {
    int n = 42;
  };
};
struct Other : Outer::B {}; // cf-fail
int main() { return Other{}.n; }
