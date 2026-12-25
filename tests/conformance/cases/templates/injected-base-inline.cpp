/* cf-test
purpose = "An inline namespace set preserves the specialization named by the qualified injected base name."
clauses = ["temp.local", "basic.lookup.qual", "class.base.init"]
mode = "run"
result = 42
*/
inline namespace inner {}
namespace lib {
template<class T> struct B { int val; B(int v):val(v){} };
template<class T> struct D : B<T> { D():D::B(42){} };
}
int main() { return lib::D<int>().val; }
