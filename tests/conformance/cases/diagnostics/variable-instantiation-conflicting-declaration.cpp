/* cf-test
purpose = "Check the type on every explicit instantiation declaration."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> T v = 42;
extern template int v<int>;
extern template long v<int>; // cf-fail
int main() { return 42; }
