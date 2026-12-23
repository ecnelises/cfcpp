/* cf-test
purpose = "Adjust the pointer to the deduced second base"
clauses = ["temp.deduct.call","conv.ptr"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct B {
  T x;
};
struct X {
  int a;
};
struct D : X, B<int> {};
template <class T> int f(const B<T> *s) { return s->x; }
int main() {
  D s{{9}, {42}};
  return f(&s);
}
