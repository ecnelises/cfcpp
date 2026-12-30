/* cf-test
purpose = "Two declarations of the same partial specialization cannot disagree on their type."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> int v = 0;
template<class T> extern int v<T *>;
template<class U> extern short v<U *>; // cf-fail
int main() { return 42; }
