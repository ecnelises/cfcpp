/* cf-test
purpose = "Default a destructor outside its class template."
clauses = ["temp.mem.func","class.dtor","dcl.fct.def.default"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T n;
  ~X();
};
template <class T> X<T>::~X() = default;
int main() {
  X<int> a{42};
  return a.n;
}
