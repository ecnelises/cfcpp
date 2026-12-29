/* cf-test
purpose = "Reject a declaration that consumes the intended return type as part of the qualifier."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
template<class T> typename T::iterator begin(T &x) { return x.n; }
class X {
public:
  using iterator = int;
  template<class T> friend typename T::iterator ::L::begin(T &); // cf-fail
private:
  int n = 42;
};
} // namespace L
int main() {
  L::X x;
  return L::begin(x);
}
