/* cf-test
purpose = "Expand a member function parameter pack over the enclosing class state."
clauses = ["temp.mem","temp.variadic"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T n;
  template <class... A> int f(A... a);
};
template <class T> template <class... A> int X<T>::f(A... a) {
  return (n + ... + a);
}
int main() { return X<int>{9}.f(10, 11, 12); }
