/* cf-test
purpose = "Grant mutable access through a dependent lvalue reference."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> void set(T &x) { x.n = 42; }
class X {
public:
  int read() { return n; }

private:
  template<class U> friend void L::set(U &);
  int n = 0;
};
} // namespace L
int main() {
  L::X x;
  L::set(x);
  return x.read();
}
