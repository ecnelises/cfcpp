/* cf-test
purpose = "Use a private type alias of a befriending class in a base template argument."
clauses = ["class.friend", "class.access"]
mode = "run"
result = 42
*/
template<class T> struct Base {
  int n = 42;
};
class X {
  friend struct F;
  using I = int;
};
struct F : Base<X::I> {};
int main() { return F{}.n; }
