/* cf-test
purpose = "Keep a forward specialization while registering the primary initializer for other arguments."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
};
template<> int A<int>::n;
template<class T> int A<T>::n = 2;
template<> int A<int>::n = 40;
int main() { return A<int>::n + A<long>::n; }
