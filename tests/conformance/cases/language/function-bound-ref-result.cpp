/* cf-test
purpose = "Return a function specialization by reference."
clauses = ["over.over", "dcl.init.ref"]
mode = "run"
result = 42
*/
template<class T> T f() { return 42; }
int (&get())() { return f; }
int main() { return get()(); }
