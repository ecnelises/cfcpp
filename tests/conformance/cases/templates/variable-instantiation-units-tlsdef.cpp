/* cf-test
purpose = "Link an explicit thread-local variable template definition."
clauses = ["temp.explicit", "temp.inst", "basic.link", "dcl.stc"]
units = ["units/variable-instantiation-units-tlsdef.cc"]
mode = "run"
result = 42
*/
template<class T> extern thread_local T v;
extern template thread_local int v<int>;
int main() { return v<int>; }
