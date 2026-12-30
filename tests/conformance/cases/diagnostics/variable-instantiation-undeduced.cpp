/* cf-test
purpose = "Do not deduce the written type from a separate explicit instantiation."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> auto v = 42;
template auto v<int>; // cf-fail
int main() { return 42; }
