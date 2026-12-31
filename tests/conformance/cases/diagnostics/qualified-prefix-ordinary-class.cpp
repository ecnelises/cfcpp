/* cf-test
purpose = "A template prefix cannot turn an ordinary member class into a template."
clauses = ["temp.names", "stmt.ambig"]
mode = "diagnose"
code = "E.template"
*/
struct S {
  struct A {
    int x = 42;
  };
};
int main() {
  S::template A v; // cf-fail
  return v.x;
}
