/* cf-test
purpose = "Run the out-of-class destructor as an automatic object leaves its block."
clauses = ["temp.mem.func","class.dtor"]
mode = "run"
result = 42
*/
int count;
template <class T> struct X {
  T x;
  X(T);
  ~X();
};
template <class U> X<U>::X(U y) : x{y} {}
template <class T> X<T>::~X() { count += x; }
int main() {
  {
    X<int> x(42);
  }
  return count;
}
