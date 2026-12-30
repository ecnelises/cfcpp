/* cf-test
purpose = "Reject static on an explicit instantiation."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> T v = 42;
template static int v<int>; // cf-fail
int main() { return 42; }
