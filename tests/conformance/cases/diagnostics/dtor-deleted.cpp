/* cf-test
purpose = "An object definition potentially invokes its destructor."
clauses = ["class.dtor","except.spec"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct T {
  ~T() = delete;
};
int main() {
  T value; // cf-fail
}
