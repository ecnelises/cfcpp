/* cf-test
purpose = "A private base copy constructor deletes the implicit derived copy."
clauses = ["class.copy.ctor","class.access.base"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct Base {
  Base() = default;

private:
  Base(const Base &) = default;
};
struct D : Base {};
int main() {
  D a;
  D b = a; // cf-fail
}
