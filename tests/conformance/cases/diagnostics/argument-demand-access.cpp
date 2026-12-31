/* cf-test
purpose = "Check accessibility of the constructor named by an unused default."
clauses = ["temp.inst", "dcl.fct.default", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> class Handle { Handle(T *); };
struct Forward;
struct Pass {
  Pass(Handle<Forward> fs = nullptr); // cf-fail
};
int main() { return 42; }
