/* cf-test
purpose = "Substitute class and conversion parameters in a definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.fct", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
template <class A> struct C {
  template <class T> explicit(sizeof(T) == sizeof(A)) operator T() const;
};
template <class A> template <class U> C<A>::operator U() const { return 21; }
int main() {
  C<int> c;
  char k = c;
  return k + static_cast<int>(c);
}
