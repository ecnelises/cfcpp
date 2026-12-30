/* cf-test
purpose = "Keep the explicit array bound without instantiating its initializer."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> int v[2] = {T::missing, 0};
extern template int v<int>[2];
int main() { return 42; }
