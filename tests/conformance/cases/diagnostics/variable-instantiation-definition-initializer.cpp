/* cf-test
purpose = "An explicit definition must instantiate its initializer even when unused."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int v = T::missing; // cf-fail
template int v<int>;
int main() { return 42; }
