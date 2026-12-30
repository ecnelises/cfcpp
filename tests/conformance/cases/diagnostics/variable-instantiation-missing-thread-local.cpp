/* cf-test
purpose = "Keep thread_local on every declaration of a thread-local object."
clauses = ["temp.explicit", "dcl.stc"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> thread_local T v = 42;
template int v<int>; // cf-fail
int main() { return 42; }
