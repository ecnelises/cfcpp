/* cf-test
purpose = "An unused template candidate does not contribute a default to a call won by a non-template."
clauses = ["basic.def.odr", "temp.param", "over.match.best"]
mode = "run"
result = 42
units = ["units/odr-template-default-unchosen.cc"]
*/
template<int N> int query(long);
inline int query(int x) { return x; }
inline int check() { return query(21); }
int peer();
int main() { return check() + peer(); }
