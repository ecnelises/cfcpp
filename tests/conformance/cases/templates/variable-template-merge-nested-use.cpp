/* cf-test
purpose = "Define the member after the enclosing class and member specialization have been used."
clauses = ["temp.mem", "temp.inst"]
mode = "run"
result = 42
*/
template<class I> struct X {
  template<class T> static I v;
};
int get() { return X<int>::v<short>; }
template<class U> template<class V> U X<U>::v = 42;
int main() { return get(); }
