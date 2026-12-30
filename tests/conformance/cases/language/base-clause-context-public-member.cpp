/* cf-test
purpose = "Derive a public nested class using an enclosing private type alias."
clauses = ["basic.scope.class"]
mode = "run"
result = 42
*/
template<class> struct Base {
  int n = 42;
};
class X {
public:
  struct Y;

private:
  using I = int;
};
struct X::Y : Base<I> {};
int main() { return X::Y{}.n; }
