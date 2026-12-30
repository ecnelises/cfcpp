/* cf-test
purpose = "Resolve a class in a nested namespace when defining a member template."
clauses = ["class.static.data", "temp.mem"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  template<class T> static T v;
};
} // namespace N
template<class U> U N::X::v = 42;
int main() { return N::X::v<int>; }
