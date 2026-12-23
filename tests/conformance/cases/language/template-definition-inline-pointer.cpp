/* cf-test
purpose = "Resolve the address of a preceding inline static data member."
clauses = ["temp.inst","class.static.data"]
mode = "run"
result = 42
*/
template <class T> struct X {
  inline static T n = 42;
  inline static T *p = &n;
};
int main() { return *X<int>::p; }
