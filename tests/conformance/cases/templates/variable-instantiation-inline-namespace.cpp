/* cf-test
purpose = "Find a variable template in an inline namespace."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
namespace A {
inline namespace B {
template<class T> T v = 42;
}
template int v<int>;
} // namespace A
int main() { return A::v<int>; }
