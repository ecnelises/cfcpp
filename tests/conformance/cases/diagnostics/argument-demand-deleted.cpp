/* cf-test
purpose = "Reject a deleted constructor during declaration checking even without a call."
clauses = ["temp.inst", "dcl.fct.default", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
template<class T> struct Handle { Handle(T *) = delete; };
struct Forward;
struct Pass {
  Pass(Handle<Forward> fs = nullptr); // cf-fail
};
int main() { return 42; }
