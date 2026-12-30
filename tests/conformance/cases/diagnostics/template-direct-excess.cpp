/* cf-test
purpose = "Multiple initializers cannot initialize an int specialization."
clauses = ["dcl.ambig.res", "dcl.init"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> constexpr T value(1, 2); // cf-fail
int main() { return value<int>; }
