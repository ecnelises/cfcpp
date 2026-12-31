/* cf-test
purpose = "A template prefix is invalid on an ordinary member type even inside sizeof."
clauses = ["temp.names", "expr.sizeof"]
mode = "diagnose"
code = "E.template"
*/
struct S {
  struct A {
    int x = 42;
  };
};
int main() { return sizeof(S::template A) == sizeof(int) ? 42 : 1; } // cf-fail
