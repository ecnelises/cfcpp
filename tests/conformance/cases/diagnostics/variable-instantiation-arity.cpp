/* cf-test
purpose = "Reject excess template arguments."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template"
*/
template<class T> T v = 42;
template int v<int, int>; // cf-fail
int main() { return 42; }
