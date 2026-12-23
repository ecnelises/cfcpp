/* cf-test
purpose = "Instantiate the dependent member definition when its function is called."
clauses = ["temp.inst","temp.mem.func"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> struct X {
  int f();
};
template <class T> int X<T>::f() { return T::bad; } // cf-fail
int main() { return X<int>().f(); }
