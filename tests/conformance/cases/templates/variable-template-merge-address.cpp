/* cf-test
purpose = "An existing pointer to a specialization designates the supplied definition."
clauses = ["temp.inst", "basic.link"]
mode = "run"
result = 42
*/
template<class T> extern int v;
int *p = &v<long>;
template<class U> int v = 42;
int main() { return *p; }
