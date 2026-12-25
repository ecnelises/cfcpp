/* cf-test
purpose = "An out-of-class definition uses the spelling of the parameter on that definition for class lookup."
clauses = ["temp.local", "class.member.lookup", "temp.dep.type"]
mode = "run"
result = 42
*/
struct Base { using U = long; };
template<class T> struct Derived : Base { int run(); };
template<class U> int Derived<U>::run() { return sizeof(U) == sizeof(long) ? 42 : 1; }
int main() { Derived<char> d; return d.run(); }
