/* cf-test
purpose = "Reject a range with incomplete elements before forming the endpoint expressions."
clauses = ["stmt.ranged", "dcl.array"]
mode = "diagnose"
code = "E.type.incomplete"
*/
struct D;
extern D a[2];
void f() {
  for (auto &x : a) // cf-fail
    (void)x;
}
int main() { return 42; }
struct D {};
D a[2];
