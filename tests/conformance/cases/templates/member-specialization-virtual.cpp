/* cf-test
purpose = "Honor a virtual member specialization in the instantiated class vtable."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> struct A { virtual int value(int n) const; };
template<> int A<int>::value(int n) const { return n+2; }
int main() { A<int> a; return a.value(40); }
