/* cf-test
purpose = "Reject projection of a field of the aliased struct."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.lookup.member"
*/
struct C {
  using A = struct {
    int x;
  };
};
int main() {
  C c;
  return c.x; // cf-fail
}
