/* cf-test
purpose = "Resolve a relative namespace qualifier in an enclosing namespace."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
namespace N {
namespace A {
template<class T> T v = 42;
}
template int A::v<int>;
} // namespace N
int main() { return N::A::v<int>; }
