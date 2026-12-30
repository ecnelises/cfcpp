/* cf-test
purpose = "An extern declaration with an initializer defines the variable template."
clauses = ["basic.def.odr", "basic.def"]
mode = "run"
result = 42
*/
template<class T> extern T v = 42;
int main() { return v<int>; }
