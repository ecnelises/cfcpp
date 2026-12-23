/* cf-test
purpose = "A member type need only be complete at class instantiation."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct X;
template <class T> struct A {
  T value;
};
using Y = A<X>;
struct X {
  int i = 42;
};
int main() {
  Y a;
  return a.value.i;
}
