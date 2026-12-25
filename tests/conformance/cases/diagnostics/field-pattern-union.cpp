/* cf-test
purpose = "Reject an instantiated union whose member type is a reference."
clauses = ["temp.inst", "class.union"]
mode = "diagnose"
code = "E.union.reference"
*/
template<class T> union Choice {
  T value; // cf-fail
};
static_assert(sizeof(Choice<int&>) != 0);
