/* cf-test
purpose = "Deduce a unique base specialization through a reference"
clauses = ["temp.deduct.call"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct B {
  T x;
};
struct D : B<int> {};
template <class T> int f(const B<T> &s) { return s.x; }
int main() {
  D s{{42}};
  return f(s);
}
