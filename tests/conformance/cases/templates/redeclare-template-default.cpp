/* cf-test
purpose = "Inherited template defaults name earlier parameters by position."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class T = int, class U = T> U val();
template <class X, class Y> Y val() { return sizeof(X) == sizeof(Y) ? 42 : 0; }
int main() { return val(); }
