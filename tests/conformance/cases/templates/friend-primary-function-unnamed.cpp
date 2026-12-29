/* cf-test
purpose = "Bind unnamed forwarding parameters at the later definition."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
struct E;
struct E {
  template<class... T> friend int f(E, T &&...);
};
struct Other {
  template<class... T> friend int f(E, T &&...);
};
template<class... T> int f(E e, T &&...xs) { return 42; }
int test() { return f(E{}, 42); }
} // namespace L
int main() { return L::test(); }
