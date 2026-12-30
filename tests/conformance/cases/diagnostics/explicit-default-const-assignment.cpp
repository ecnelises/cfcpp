/* cf-test
purpose = "Reject a separately defaulted copy assignment with a const scalar field."
clauses = ["dcl.fct.def.default", "temp.explicit", "class.copy.assign"]
mode = "diagnose"
code = "E.member.defaulted"
*/
template<class T> struct X {
  const T field;
  X &operator=(const X &);
};
template<class T> X<T> &X<T>::operator=(const X &) = default; // cf-fail
template struct X<int>;
int main() { return 42; }
