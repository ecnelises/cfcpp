/* cf-test
purpose = "Emit a definition with no local user and link a separately compiled extern instantiation."
clauses = ["temp.explicit", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-explicit.cc"]
mode = "run"
result = 42
*/
template<class T> extern T v;
extern template int v<int>;
int main() { return v<int>; }
