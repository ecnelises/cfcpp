/* cf-test
purpose = "Rename the enclosing and inner parameters independently."
clauses = ["temp.mem", "class.static.data"]
mode = "run"
result = 42
*/
template<class I> struct X {
  template<class T> static T v;
};
template<class U> template<class V> V X<U>::v = 42;
int main() { return X<char>::v<int>; }
