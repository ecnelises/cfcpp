/* cf-test
purpose = "An inaccessible or deleted member destructor deletes the implicit outer destructor."
clauses = ["class.dtor","except.spec"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct T {
  ~T() = delete;
};
struct Outer {
  T item;
};
int main() {
  Outer value; // cf-fail
}
