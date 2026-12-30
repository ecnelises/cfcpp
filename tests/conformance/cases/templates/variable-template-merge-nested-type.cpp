/* cf-test
purpose = "Preserve the dependency on an enclosing type parameter."
clauses = ["temp.mem", "class.static.data"]
mode = "run"
result = 42
*/
template<class I> struct X {
  template<class T> static I v;
};
template<class U> template<class V> U X<U>::v = 42;
int main() { return X<int>::v<char>; }
