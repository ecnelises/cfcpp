/* cf-test
purpose = "Deny access to a class which did not grant friendship."
clauses = ["temp.friend", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
namespace L {
struct E;
struct E {
  template<class... T> friend int f(E e, T &&...t);

private:
  static constexpr int n = 13;
};
struct Other {
private:
  static constexpr int n = 29;
};
template<class... T> int f(E e, T &&...y) {
  return E::n + Other::n; // cf-fail
}
int test() { return f(E{}, 42); }
} // namespace L
int main() { return L::test(); }
