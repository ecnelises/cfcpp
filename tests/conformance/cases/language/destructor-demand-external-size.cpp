/* cf-test
purpose = "Delay a nonvirtual out-of-class destructor on a size query."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
template <class T> struct X {
  ~X();
};
template <class T> X<T>::~X() { T::missing(); }
int main() { return sizeof(X<int>) > 0 ? 42 : 1; }
