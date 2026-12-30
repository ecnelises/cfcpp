/* cf-test
purpose = "A definition cannot replace a dependent partial specialization type by a fixed int."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> int v = 0;
template<class T> extern T v<T *>;
template<class T> int v<T *> = 42; // cf-fail
int main() { return 42; }
