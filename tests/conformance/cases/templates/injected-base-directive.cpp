/* cf-test
purpose = "An unrelated using-directive does not erase a qualified injected base specialization in an initializer."
clauses = ["temp.local", "basic.lookup.qual", "class.base.init"]
mode = "run"
result = 42
*/
namespace empty {} using namespace empty;
namespace lib {
template<class T> struct B { int val; B(int v):val(v){} };
template<class T> struct D : B<T> { D():D::B(42){} };
}
int main() { return lib::D<int>().val; }
