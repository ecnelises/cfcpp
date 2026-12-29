/* cf-test
purpose = "Grant access to private members of both classes to one pack specialization."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
struct E;
struct E {
  template<class... T> friend int f(E e, T &&...t);

private:
  static constexpr int n = 13;
};
struct Other {
  template<class... T> friend int f(E e, T &&...t);

private:
  static constexpr int n = 29;
};
template<class... T> int f(E e, T &&...y) { return E::n + Other::n; }
int test() { return f(E{}, 42); }
} // namespace L
int main() { return L::test(); }
