/* cf-test
purpose = "Resolve array-valued variable templates with type and constant arguments."
clauses = ["temp.explicit", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-array.cc"]
mode = "run"
result = 42
*/
template<class T, int N> extern T v[N];
extern template int v<int, 2>[2];
int main() { return v<int, 2>[0] + v<int, 2>[1]; }
