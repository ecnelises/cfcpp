/* cf-test
purpose = "A definition can introduce inline after an extern declaration."
clauses = ["basic.def.odr", "dcl.inline"]
mode = "run"
result = 42
*/
template<class T> extern T v;
template<class U> inline U v = 42;
int main() { return v<int>; }
