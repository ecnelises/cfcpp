/* cf-test
purpose = "Resolve both levels of a nested namespace after a dependent type."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace M {
namespace L {
template<class T> typename T::iterator begin(T &x) { return x.n; }
class X {
public:
  using iterator = int;
  template<class T> friend typename T::iterator M::L::begin(T &);

private:
  int n = 42;
};
} // namespace L
} // namespace M
int main() {
  M::L::X x;
  return M::L::begin(x);
}
