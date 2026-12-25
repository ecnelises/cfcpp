/* cf-test
purpose = "Completing a class requires the definition of its by-value field type."
clauses = ["temp.inst", "basic.types"]
mode = "diagnose"
code = "E.sema"
*/
struct Missing;
template<class T> struct Container {
  T value; // cf-fail
};
static_assert(sizeof(Container<Missing>) != 0);
