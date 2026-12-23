/* cf-test
purpose = "Recognize equivalent partial specializations after parameter renaming."
clauses = ["basic.def.odr","temp.inst"]
mode = "diagnose"
code = "E.template.redecl"
*/
template <class T> struct X {};
template <class T> struct X<T *> {
  int k;
};
template <class U> struct X<U *> { // cf-fail
  int v;
};
