/* cf-test
purpose = "An enumeration reference cannot be promoted into a modifiable integer."
clauses = ["over.built"]
mode = "diagnose"
code = "E.sema"
*/
enum E { v };
struct C {
  E n;
  operator E &() { return n; }
};
int main() {
  C c{};
  ++c; // cf-fail
  return 42;
}
