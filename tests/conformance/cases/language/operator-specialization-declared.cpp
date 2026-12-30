/* cf-test
purpose = "Use a declared specialization before its definition."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int operator*() { return 0; }
};
template<> int A<int>::operator*();
int get(A<int> a) { return *a; }
template<> int A<int>::operator*() { return 42; }
int main() { return get({}); }
