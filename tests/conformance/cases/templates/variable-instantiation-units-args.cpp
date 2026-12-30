/* cf-test
purpose = "Retain a constant argument pack in the definition and reference."
clauses = ["temp.explicit", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-args.cc"]
mode = "run"
result = 42
*/
template<int... I> extern int v;
extern template int v<20, 22>;
int main() { return v<20, 22>; }
