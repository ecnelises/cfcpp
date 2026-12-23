/* cf-test
purpose = "Find a matching indirect specialization past another template"
clauses = ["temp.deduct.call"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct B {
  T x;
};
template <class U> struct X : B<int> {};
struct D : X<bool> {};
template <class T> int f(B<T> &s) { return s.x; }
int main() {
  D s{{{42}}};
  return f(s);
}
