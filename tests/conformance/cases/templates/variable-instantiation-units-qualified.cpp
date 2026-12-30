/* cf-test
purpose = "Preserve the variable template namespace in both explicit instantiation forms."
clauses = ["temp.explicit", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-qualified.cc"]
mode = "run"
result = 42
*/
namespace A {
template<class T> extern T v;
}
extern template int A::v<int>;
int main() { return A::v<int>; }
