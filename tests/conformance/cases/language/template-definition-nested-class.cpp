/* cf-test
purpose = "Define an ordinary member of a class nested within a class template."
clauses = ["temp.mem.class","temp.mem.func"]
mode = "run"
result = 42
*/
template <class T> struct X {
  struct Inner {
    T f();
  };
};
template <class T> T X<T>::Inner::f() { return 42; }
int main() { return X<int>::Inner().f(); }
