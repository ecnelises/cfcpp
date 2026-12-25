/* cf-test
purpose = "Merging defaults from two declarations still forbids an intervening gap."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.template.parameter"
*/
template<class T, class U, class V = int> struct X;
template<class A = int, class B, class C> struct X {}; // cf-fail
int main() { return 42; }
