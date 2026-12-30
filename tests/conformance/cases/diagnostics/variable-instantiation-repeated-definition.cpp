/* cf-test
purpose = "Diagnose a duplicate explicit instantiation definition."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> T v = 42;
template int v<int>;
template int v<int>; // cf-fail
int main() { return 42; }
