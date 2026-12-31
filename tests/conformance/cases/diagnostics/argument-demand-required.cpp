/* cf-test
purpose = "A used implicit conversion must instantiate its constructor definition."
clauses = ["temp.inst", "dcl.fct.default", "class.conv.ctor"]
mode = "diagnose"
code = "E.lookup.member"
*/
template<class T> struct Handle {
  Handle(T *p) { if (p) p->retain(); } // cf-fail
};
struct Forward;
int run(Handle<Forward> = nullptr);
int main() { return run(); }
