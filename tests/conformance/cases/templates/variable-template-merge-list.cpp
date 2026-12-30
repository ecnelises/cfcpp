/* cf-test
purpose = "A braced initializer defines the previously declared template."
clauses = ["basic.def.odr", "dcl.init.list"]
mode = "run"
result = 42
*/
template<class T> extern T v;
template<class U> U v{42};
int main() { return v<int>; }
