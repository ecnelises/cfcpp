/* cf-test
purpose = "A partial specialization of the granted primary has access to the same private member."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
class X {
  template<class> friend struct F;
  int x = 42;
};
template<class> struct F;
template<class T> struct F<T *> {
  int f() { return X{}.x; }
};
int main() { return F<char *>{}.f(); }
