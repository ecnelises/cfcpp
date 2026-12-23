/* cf-test
purpose = "Instantiate a destructor defined outside the primary template."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
int n = 0;
template <class T> struct X {
  ~X();
};
template <class T> X<T>::~X() { n += 42; }
int main() {
  {
    X<int> x;
  }
  return n;
}
