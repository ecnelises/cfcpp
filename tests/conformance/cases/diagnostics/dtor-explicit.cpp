/* cf-test
purpose = "An explicit destructor call must name a usable destructor."
clauses = ["class.dtor","except.spec"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct T {
  ~T() = delete;
};
void destroy(T *p) {
  p->~T(); // cf-fail
}
