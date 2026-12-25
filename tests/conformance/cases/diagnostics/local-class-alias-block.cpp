/* cf-test
purpose = "A qualified name cannot make a local class visible outside its block."
clauses = ["basic.lookup.qual", "basic.scope.block"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  { struct A { using type = int; }; }
  A::type n = 42; // cf-fail
  return n;
}
