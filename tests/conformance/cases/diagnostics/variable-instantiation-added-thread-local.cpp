/* cf-test
purpose = "A written instantiation cannot change the primary's storage duration."
clauses = ["temp.explicit", "dcl.stc"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> T v = 42;
template thread_local int v<int>; // cf-fail
int main() { return 42; }
