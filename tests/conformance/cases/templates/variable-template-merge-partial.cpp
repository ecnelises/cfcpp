/* cf-test
purpose = "Merge a pointer specialization with its matching declaration."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
template<class T> int v = 0;
template<class T> extern int v<T *>;
template<class U> int v<U *> = 42;
int main() { return v<int *>; }
