/* cf-test
purpose = "Reject inline on the explicit instantiation itself."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> T v = 42;
template inline int v<int>; // cf-fail
int main() { return 42; }
