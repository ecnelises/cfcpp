/* cf-test
purpose = "An unavailable alias on a class argument discards the corresponding guide."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct X {
  T n;
  X(T x) : n(x) {}
};
template <class I, class A = typename I::type> X(I) -> X<A>;
struct Tag {
  int n;
};
int main() {
  X x(Tag{42});
  return x.n.n;
}
