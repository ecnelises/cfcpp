/* cf-test
purpose = "Allow a pack-dependent alias used only by another candidate."
clauses = ["over.match.class.deduct","temp.deduct"]
mode = "run"
result = 42
hosted = false
*/
template <class T, class... U> struct C {
  using P = C<T, U...>;
  int n;
  C(T a, U...) : n(a) {}
  C(float, T, const P &);
};
int main() {
  C x(42, 1);
  return x.n;
}
