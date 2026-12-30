/* cf-test
purpose = "Define a private nested class of a class template."
clauses = ["class.access"]
mode = "run"
result = 42
*/
template<class T> struct O {
private:
  struct I;

public:
  static int f();
};
template<class T> struct O<T>::I {
  T v = 42;
};
template<class T> int O<T>::f() { return I{}.v; }
int main() { return O<int>::f(); }
