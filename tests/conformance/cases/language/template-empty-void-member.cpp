/* cf-test
purpose = "Use a member alias in a member function template."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
template<class T> struct C {
  using V = void;
  template<class U> int f(V) { return U(42); }
};
int main() { return C<int>{}.f<int>(); }
