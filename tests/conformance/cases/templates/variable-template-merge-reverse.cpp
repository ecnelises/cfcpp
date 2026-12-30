/* cf-test
purpose = "A later extern declaration preserves the previous definition."
clauses = ["basic.def.odr", "dcl.stc"]
mode = "run"
result = 42
*/
template<class T> int v = 42;
template<class U> extern int v;
int main() { return v<int>; }
