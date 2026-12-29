/* cf-test
purpose = "Rename the type pack between friend declaration and definition."
clauses = ["temp.friend", "temp.over.link"]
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
template<class... U> int f(E e, U &&...xs) { return 42; }
int test() { return f(E{}, 42); }
} // namespace L
int main() { return L::test(); }
