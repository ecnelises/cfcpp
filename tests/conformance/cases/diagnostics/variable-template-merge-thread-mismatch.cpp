/* cf-test
purpose = "A definition must retain thread_local."
clauses = ["temp.inst", "dcl.stc"]
mode = "diagnose"
code = "E.decl.thread"
*/
template<class T> extern thread_local int v;
template<class T> int v = 42; // cf-fail
int main() { return v<int>; }
