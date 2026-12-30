/* cf-test
purpose = "Validate the underlying type of a for-init enum."
clauses = ["stmt.pre", "dcl.enum"]
mode = "diagnose"
code = "E.enum.base"
*/
int main() {
  for (enum : double{A = 2} v = A;;) // cf-fail
    return v;
}
