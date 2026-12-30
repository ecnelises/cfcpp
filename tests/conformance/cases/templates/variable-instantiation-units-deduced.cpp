/* cf-test
purpose = "Deduce the specialization type on both sides of an extern instantiation."
clauses = ["temp.explicit", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-deduced.cc"]
mode = "run"
result = 42
*/
template<class T> auto v = T(42);
extern template int v<int>;
int main() { return v<int>; }
