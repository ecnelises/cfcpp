/* cf-test
purpose = "The primary's substituted type cannot override the selected specialization."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> T v = {};
template<class T> long v<T *> = 42;
template int *v<int *>; // cf-fail
int main() { return 42; }
