/* cf-test
purpose = "Apply the enclosing class access level to injected member names."
clauses = ["class.union.anon","class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class S {
  union {
    int a;
    int b;
  };
};
int f(S s) { return s.b; } // cf-fail
