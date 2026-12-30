/* cf-test
purpose = "Multiple declarations can precede a direct-initialized definition."
clauses = ["basic.def.odr", "dcl.init"]
mode = "run"
result = 42
*/
template<class T> extern T v;
template<class U> extern U v;
template<class V> V v(42);
int main() { return v<int>; }
