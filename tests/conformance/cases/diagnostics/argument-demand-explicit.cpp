/* cf-test
purpose = "An unused parameter default still requires an implicit conversion."
clauses = ["temp.inst", "dcl.fct.default", "class.conv.ctor"]
mode = "diagnose"
code = "E.type.conversion"
*/
template<class T> struct Handle { explicit Handle(T *); };
struct Forward;
struct Pass {
  Pass(Handle<Forward> fs = nullptr); // cf-fail
};
int main() { return 42; }
