/* cf-test
purpose = "Share an externally linked constexpr variable template across translation units."
clauses = ["basic.def.odr", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-constant.cc"]
mode = "run"
result = 42
*/
template<class T> constexpr T v = 21;
const int *address();
int main() { return address() == &v<int> ? *address() + v<int> : 1; }
