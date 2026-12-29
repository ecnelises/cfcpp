/* cf-test
purpose = "Keep a dependent iterator return type separate from the friend qualifier."
clauses = ["temp.friend", "dcl.meaning"]
mode = "run"
result = 42
*/
namespace L {
template<class T> typename T::iterator begin(T &x) { return x.n; }
class X {
public:
  using iterator = int;
  template<class T> friend typename T::iterator L::begin(T &);

private:
  int n = 42;
};
} // namespace L
int main() {
  L::X x;
  return L::begin(x);
}
