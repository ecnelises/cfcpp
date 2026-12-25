/* cf-test
purpose = "Define the method of a nested class in a full specialization without a template-head."
clauses = ["temp.expl.spec", "class.mfct"]
mode = "run"
result = 42
*/
template<class T> struct X {};
template<> struct X<int> { struct Inner { int f(); }; };
int X<int>::Inner::f() { return 42; }
int main() { return X<int>::Inner{}.f(); }
