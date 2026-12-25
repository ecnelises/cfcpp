/* cf-test
purpose = "Corresponding defaults can evaluate the same dependent call in both instantiated bodies."
clauses = ["basic.def.odr", "temp.param", "temp.inst"]
mode = "run"
result = 42
units = ["units/odr-template-default-dependent-same.cc"]
*/
constexpr int size(int x) { return x; }
template<class T, int N = size(T{21})> int query(T) { return N; }
template<class T> int invoke(T x) { return query(x); }
inline int check() { return invoke(0); }
int peer();
int main() { return check() + peer(); }
