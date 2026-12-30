/* cf-test
purpose = "Supply a definition after the explicit instantiation in its translation unit."
clauses = ["temp.explicit", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-before.cc"]
mode = "run"
result = 42
*/
template<class T> extern T v;
extern template int v<int>;
int main() { return v<int>; }
