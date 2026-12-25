/* cf-test
purpose = "Different partial specialization patterns remain independent."
clauses = ["basic.def.odr", "temp.pre"]
mode = "run"
result = 42
units = ["units/odr-template-disjoint.cc"]
*/
template<class T> struct Box;
template<class T> struct Box<T &> { int n = 22; };
int peer();
int main() { return peer() + Box<int &>{}.n; }
