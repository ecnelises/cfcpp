/* cf-test
purpose = "Whitespace and comments in the used constant template argument do not change token identity."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-template-default-same.cc"]
*/
template<int N = 20 /*same*/ +1> int query();
template<int N> int query() { return N; }
inline int check() { return query<>(); }
int peer();
int main() { return check() + peer(); }
