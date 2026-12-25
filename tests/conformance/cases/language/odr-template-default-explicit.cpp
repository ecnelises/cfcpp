/* cf-test
purpose = "An explicitly supplied type suppresses a default that is visible in only one translation unit."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-template-default-explicit.cc"]
*/
template<class T> int query() { return 21; }
inline int check() { return query<int>(); }
int peer();
int main() { return check() + peer(); }
