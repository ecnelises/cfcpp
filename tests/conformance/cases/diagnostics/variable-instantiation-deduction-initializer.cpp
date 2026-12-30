/* cf-test
purpose = "An extern declaration still needs an initializer for placeholder deduction."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> auto v = T::bad; // cf-fail
extern template int v<int>;
int main() { return 42; }
