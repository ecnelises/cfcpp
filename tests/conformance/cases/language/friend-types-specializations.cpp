/* cf-test
purpose = "Grant friendship to selected specializations."
clauses = ["class.friend", "temp.friend"]
mode = "run"
result = 42
years = [26]
*/
template <class> struct A;
class X {
  friend A<int>, A<long>;
  int n = 21;
};
template <class T> struct A {
  static int get(X x) { return x.n; }
};
int main() { return A<int>::get({}) + A<long>::get({}); }
