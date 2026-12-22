/* cf-test
purpose = "The destructor must be usable even if the deleted pointer could be null."
clauses = ["class.dtor","except.spec"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct T {
  ~T() = delete;
};
void destroy(T *p) {
  delete p; // cf-fail
}
