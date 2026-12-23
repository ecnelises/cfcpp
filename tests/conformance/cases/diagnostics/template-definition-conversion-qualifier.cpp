/* cf-test
purpose = "Require a matching object qualifier on a conversion function."
clauses = ["temp.mem.func","class.conv.fct"]
mode = "diagnose"
code = "E.member.definition"
*/
template <class T> struct X {
  operator T() const;
};
template <class T> X<T>::operator T() { return T(); } // cf-fail
X<int> x;
