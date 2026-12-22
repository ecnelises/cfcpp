/* cf-test
purpose = "A discarded class prvalue requires an available destructor."
clauses = ["class.dtor","except.spec"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct T {
  ~T() = delete;
};
int main() {
  T{}; // cf-fail
}
