/* cf-test
purpose = "Successful deduction does not use an available template default."
clauses = ["basic.def.odr", "temp.param", "temp.deduct.call"]
mode = "run"
result = 42
units = ["units/odr-template-default-deduced.cc"]
*/
template<class T> int query(T x) { return x; }
inline int check() { return query(21); }
int peer();
int main() { return check() + peer(); }
