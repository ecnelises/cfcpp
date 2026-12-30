/* cf-test
purpose = "Reject a second declarator on the same instantiation."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> T v = 42;
template<class T> T w = 0;
template int v<int>, w<int>; // cf-fail
int main() { return 42; }
