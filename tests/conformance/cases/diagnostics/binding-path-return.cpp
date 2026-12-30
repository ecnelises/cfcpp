/* cf-test
purpose = "Reject returning a reference to a member of either temporary in a conditional expression."
clauses = ["stmt.return", "class.temporary"]
mode = "diagnose"
code = "E.return.temporary"
years = [26]
*/
struct A {
  int a, b;
};
const int &pick(bool c) { return c ? A{42, 0}.a : A{7, 4}.b; } // cf-fail
int main() { return 0; }
