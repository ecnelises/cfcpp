/* cf-test
purpose = "Resolve alias templates in functional casts and temporary list initialization."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "run"
result = 42
*/
template <class T> struct B {
  T value;
  B(T x) : value(x) {}
};
template <class T> struct C : B<T> {
  using B<T>::B;
};

template <class T> using A = B<T>;
int main() { return A(40).value + A{2}.value; }
