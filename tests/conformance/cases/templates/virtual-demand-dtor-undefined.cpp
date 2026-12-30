/* cf-test
purpose = "Explicit class instantiation does not instantiate a still undefined member."
clauses = ["class.dtor", "temp.explicit"]
mode = "run"
result = 42
*/
int v;
template<class T> struct S {
  virtual ~S();
};
template struct S<int>;
template<class T> S<T>::~S() { v = 1; }
template<> S<int>::~S() { v = 42; }
int main() {
  {
    S<int> s;
  }
  return v;
}
