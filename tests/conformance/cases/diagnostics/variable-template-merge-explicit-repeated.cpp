/* cf-test
purpose = "Reject duplicate explicit specialization definitions."
clauses = ["temp.spec", "basic.def.odr"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> int v;
template<> int v<int> = 1;
template<> int v<int> = 42; // cf-fail
int main() { return v<int>; }
