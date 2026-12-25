/* cf-test
purpose = "The declaration and later definition of an instantiation name one overload"
clauses = ["temp.explicit", "temp.deduct.decl"]
mode = "run"
result = 42
*/
template<class T, class U> T add(T a, U b) { return a + b; }
extern template int add<int>(int, long);
extern template int add<>(int, long);
template int add(int, long);
int main() { return add(40, 2L); }
