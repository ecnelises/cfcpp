/* cf-test
purpose = "A class template parameter cannot become an empty member template parameter list."
clauses = ["temp.alias"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct C {
  using V = T;
  template<class U> int f(V) { return 42; }
};
int main() { return C<void>{}.f<int>(); } // cf-fail
