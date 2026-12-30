/* cf-test
purpose = "Resolve a class inside a namespace."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  template<class T> static inline T v = 42;
};
} // namespace N
template int N::X::v<int>;
int main() { return N::X::v<int>; }
