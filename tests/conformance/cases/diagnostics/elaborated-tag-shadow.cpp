/* cf-test
purpose = "A stand-alone nested forward declaration hides an outer class."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct S {};
struct A {
  struct S;
  struct S *p;
};
int main() {
  S s{};
  A a{&s}; // cf-fail
  return 42;
}
