/* cf-test
purpose = "Use a protected dependent alias from a friend function template."
clauses = ["class.friend", "temp.friend"]
mode = "run"
result = 42
*/
template<class T> int read(T);
struct A {
protected:
  using I = int;
};
struct B : A {
  template<class T> friend int read(T);
};
template<class T> int read(T) {
  using J = typename T::I;
  return J(42);
}
int main() { return read(B{}); }
