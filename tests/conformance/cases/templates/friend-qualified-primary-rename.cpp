/* cf-test
purpose = "Match dependent return and parameter types after renaming a template parameter."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> typename T::iterator begin(T &x) { return x.n; }
class X {
public:
  using iterator = int;
  template<class U> friend typename U::iterator L::begin(U &);

private:
  int n = 42;
};
} // namespace L
int main() {
  L::X x;
  return L::begin(x);
}
