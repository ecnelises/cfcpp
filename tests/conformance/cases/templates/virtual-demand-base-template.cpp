/* cf-test
purpose = "Constructing a derived specialization does not select the primary base function."
clauses = ["temp.inst", "class.derived"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f();
};
template<class T> struct Child : S<T> {};
Child<int> c;
template<class T> int S<T>::f() { return 1; }
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
