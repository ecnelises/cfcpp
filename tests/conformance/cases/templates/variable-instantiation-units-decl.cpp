/* cf-test
purpose = "Resolve uses through a variable template declaration with no initializer."
clauses = ["temp.explicit", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-decl.cc"]
mode = "run"
result = 42
*/
template<class T> extern T v;
int main() { return v<int>; }
