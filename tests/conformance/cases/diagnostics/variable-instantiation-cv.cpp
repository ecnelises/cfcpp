/* cf-test
purpose = "Require the const qualification of a constexpr specialization."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> constexpr T v = 42;
template int v<int>; // cf-fail
int main() { return 42; }
