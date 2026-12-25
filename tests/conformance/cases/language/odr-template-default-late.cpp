/* cf-test
purpose = "A default type supplied on an earlier declaration stays bound when a later definition renames the parameters."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-template-default-late.cc"]
*/
template<class A, class U = A> int query(A);
template<class T, class V> int query(T x) { return V(x); }
inline int check() { return query(21); }
int peer();
int main() { return check() + peer(); }
