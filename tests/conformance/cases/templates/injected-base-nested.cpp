/* cf-test
purpose = "A qualified injected base name names the specialized type in a dependent declaration."
clauses = ["temp.local", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace A {} using namespace A;
namespace ns {
template<class T> struct B { int n; B(int v):n(v){} };
template<class T> struct D : B<T> { D():D::B(42){} };
template<class T> int test() { typename D<T>::B b(42); return b.n; }
}
int main(){return ns::test<int>();}
