/* cf-test
purpose = "Instantiate a heterogeneous parameter pack."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
struct E;
struct E {
  template<class... T> friend int f(E e, T &&...t);
};
struct Other {
  template<class... T> friend int f(E e, T &&...t);
};
template<class... T> int f(E e, T &&...u) { return 42; }
int test() { return f(E{}, 1, 42, 'a'); }
} // namespace L
int main() { return L::test(); }
