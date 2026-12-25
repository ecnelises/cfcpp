/* cf-test
purpose = "Function definitions service only the demands of their corresponding overloads."
clauses = ["temp.inst", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> int get(T);
template<class T> int get(T*);
int use(int *p) { return get(p) + get(1); }
template<class R> int get(R) { return 2; }
template<class U> int get(U *p) { return *p; }
int main() { int v = 40; return use(&v); }
