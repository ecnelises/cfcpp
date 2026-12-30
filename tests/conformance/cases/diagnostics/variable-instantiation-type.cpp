/* cf-test
purpose = "Require the instantiated object type in the written declaration."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> T v = 42;
template short v<int>; // cf-fail
int main() { return 42; }
