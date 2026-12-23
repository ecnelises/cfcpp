/* cf-test
purpose = "Look up the destructor name of a class template with a namespace qualifier."
clauses = ["temp.mem.func","basic.lookup.qual","class.dtor"]
mode = "run"
result = 42
*/
namespace app {
template <class T> struct X {
  T x;
  X(T);
  ~X();
};
} // namespace app
template <class U> app::X<U>::X(U val) : x(val) {}
template <class T> app::X<T>::~X() {}
int main() { return app::X<int>(42).x; }
