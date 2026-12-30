/* cf-test
purpose = "Avoid instantiating a dependent non-constant initializer for an unused extern instantiation."
clauses = ["temp.inst", "temp.explicit"]
mode = "run"
result = 42
*/
template<class T> int v = T::missing;
extern template int v<int>;
int main() { return 42; }
