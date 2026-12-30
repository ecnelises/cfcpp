/* cf-test
purpose = "An initializer can use both enclosing and member template arguments."
clauses = ["temp.mem", "temp.param"]
mode = "run"
result = 42
*/
template<class I> struct X {
  template<class T> static int v;
};
template<class A> template<class B> int X<A>::v = sizeof(A) + sizeof(B) + 37;
int main() { return X<char>::v<int>; }
