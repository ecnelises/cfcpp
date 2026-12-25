/* cf-test
purpose = "A zero array bound in a class definition is a hard instantiation error."
clauses = ["temp.inst", "dcl.array"]
mode = "diagnose"
code = "E.type.array"
*/
template<class T, int N> struct List {
  T values[N - 1]; // cf-fail
};
static_assert(sizeof(List<int, 1>) != 0);
