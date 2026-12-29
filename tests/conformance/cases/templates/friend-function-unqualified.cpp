/* cf-test
purpose = "Find a template-id in the surrounding namespace."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T);
class X {
  friend int f<int>(int);
  static constexpr int x = 42;
};
template<class T> int f(T) { return X::x; }
} // namespace L
int main() { return L::f(1); }
