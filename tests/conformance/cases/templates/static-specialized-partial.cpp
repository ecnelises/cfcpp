/* cf-test
purpose = "Select the static member of a matching partial specialization."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct A;
template<class T> struct A<T *> {
  static int n;
};
template<> int A<int *>::n = 42;
int main() { return A<int *>::n; }
