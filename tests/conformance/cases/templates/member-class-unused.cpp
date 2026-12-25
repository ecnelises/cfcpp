/* cf-test
purpose = "An unused member class can depend on an unavailable type."
clauses = ["temp.inst", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct Outer { struct Inner { typename T::missing member; }; };
Outer<int> v;
int main() { return 42; }
