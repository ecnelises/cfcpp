/* cf-test
purpose = "Merge matching variadic friends declared in separate classes."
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
template<class... T> int f(E e, T &&...t) { return 42; }
int test() { return f(E{}, 42); }
} // namespace L
int main() { return L::test(); }
