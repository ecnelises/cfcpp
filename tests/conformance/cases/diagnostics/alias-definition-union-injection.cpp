/* cf-test
purpose = "Reject unqualified projection of a field of the aliased union."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.lookup.member"
*/
struct C {
  using A = union {
    int x;
    long y;
  };
};
int main() {
  C c;
  return c.x; // cf-fail
}
