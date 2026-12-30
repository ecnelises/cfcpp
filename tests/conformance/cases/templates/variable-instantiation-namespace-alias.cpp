/* cf-test
purpose = "Resolve a namespace alias naming the primary."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
namespace A {
template<class T> T v = 42;
}
namespace B = A;
template int B::v<int>;
int main() { return A::v<int>; }
