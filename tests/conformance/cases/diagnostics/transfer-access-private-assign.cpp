/* cf-test
purpose = "The inaccessible base operator deletes implicit copy assignment."
clauses = ["class.copy.assign","class.access.base"]
mode = "diagnose"
code = "E.assign.deleted"
*/
struct Base {
private:
  Base &operator=(const Base &) = default;
};
struct D : Base {};
int main() {
  D a, b;
  b = a; // cf-fail
}
