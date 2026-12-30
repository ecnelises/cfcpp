/* cf-test
purpose = "An extern instantiation declaration cannot name a variable template with internal linkage."
clauses = ["temp.explicit", "basic.link"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> static T v = 42;
extern template int v<int>; // cf-fail
int main() { return 42; }
