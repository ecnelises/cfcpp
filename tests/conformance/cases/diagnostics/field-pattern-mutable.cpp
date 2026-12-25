/* cf-test
purpose = "A mutable field cannot be const after substitution."
clauses = ["temp.inst", "dcl.stc"]
mode = "diagnose"
code = "E.decl.mutable"
*/
template<class T> struct Cache {
  mutable T value; // cf-fail
};
static_assert(sizeof(Cache<const int>) != 0);
