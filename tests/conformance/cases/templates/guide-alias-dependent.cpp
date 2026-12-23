/* cf-test
purpose = "Resolve a dependent alias after another parameter determines the class argument"
clauses = ["over.match.class.deduct","temp.deduct.call"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Tr {
  using type = int;
};
template <class T> struct B {
  using N = typename Tr<T>::type;
  T a;
  B(T t, N n) : a(t + n) {}
};
int main() {
  B b(40, 2);
  return b.a;
}
