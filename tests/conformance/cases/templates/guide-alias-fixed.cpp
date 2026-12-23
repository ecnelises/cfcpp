/* cf-test
purpose = "A fixed member alias is visible during overload ranking"
clauses = ["over.match.class.deduct","temp.deduct.call"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct A {
  using size_type = int;
  T value;
  A(T t, size_type n) : value(t + n) {}
};
int main() {
  A a(40, 2);
  return a.value;
}
