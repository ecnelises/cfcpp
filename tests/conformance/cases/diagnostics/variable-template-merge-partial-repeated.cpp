/* cf-test
purpose = "A renamed partial specialization cannot repeat its definition."
clauses = ["temp.spec", "basic.def.odr"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> int v;
template<class T> int v<T *> = 1;
template<class U> int v<U *> = 42; // cf-fail
int main() { return v<int *>; }
