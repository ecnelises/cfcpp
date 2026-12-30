/* cf-test
purpose = "A specialization remains distinct from its later primary definition."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
template<class T> extern T v;
template<class T> int v<T *> = 42;
template<class U> U v = 1;
int main() { return v<int *>; }
