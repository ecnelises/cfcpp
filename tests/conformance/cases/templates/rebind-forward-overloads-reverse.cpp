/* cf-test
purpose = "Resolving pending overloads in the opposite order retains the same direct calls."
clauses = ["temp.inst", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> int get(T);
template<class T> int get(T*);
int use(int *p) { return get(1) + get(p); }
template<class U> int get(U *p) { return *p; }
template<class R> int get(R) { return 2; }
int main() { int v = 40; return use(&v); }
