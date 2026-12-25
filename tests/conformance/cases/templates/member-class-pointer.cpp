/* cf-test
purpose = "A pointer to a member class does not instantiate the class body."
clauses = ["temp.inst", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct Outer { struct Inner { static_assert(sizeof(T)>1); }; };
Outer<char>::Inner *p;
int main() { return 42; }
