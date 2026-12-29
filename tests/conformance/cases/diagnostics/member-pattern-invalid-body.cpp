/* cf-test
purpose = "Check the dependent field type once an object is required."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S {
  typename T::tag t; // cf-fail
};
int main() {
  X<int>::S s;
  return 42;
}
