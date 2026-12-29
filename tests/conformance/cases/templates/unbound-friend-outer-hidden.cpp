/* cf-test
purpose = "An outer primary does not suppress a new friend in the innermost namespace."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
template<int> struct F;
namespace n {
class A {
  template<class> friend struct F;
  int x = 42;
};
template<class U> struct F {
  int f() { return A{}.x; }
};
} // namespace n
int main() { return n::F<char>{}.f(); }
