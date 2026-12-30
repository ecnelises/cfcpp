/* cf-test
purpose = "Suppress a dependent pointer initializer when only its type is needed."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> T *v = T::bad;
extern template int *v<int>;
int main() { return 42; }
