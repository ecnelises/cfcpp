/* cf-test
purpose = "A later extern declaration retains a definition with internal linkage."
clauses = ["basic.def.odr", "basic.link"]
mode = "run"
result = 42
*/
template<class T> static T v = 42;
template<class U> extern U v;
int main() { return v<int>; }
