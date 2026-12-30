/* cf-test
purpose = "Select a partial specialization without evaluating its initializer."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> int v = T::bad;
template<class T> int v<T *> = T::missing;
extern template int v<int *>;
int main() { return 42; }
