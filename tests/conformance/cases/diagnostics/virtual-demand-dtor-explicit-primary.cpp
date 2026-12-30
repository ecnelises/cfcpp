/* cf-test
purpose = "Reject specialization after instantiating a defined out-of-line destructor."
clauses = ["class.dtor", "temp.explicit"]
mode = "diagnose"
code = "E.template.specialization"
*/
int v;
template<class T> struct S {
  virtual ~S();
};
template<class T> S<T>::~S() { v = 1; }
template struct S<int>;
template<> S<int>::~S() { v = 42; } // cf-fail
int main() {
  {
    S<int> s;
  }
  return v;
}
