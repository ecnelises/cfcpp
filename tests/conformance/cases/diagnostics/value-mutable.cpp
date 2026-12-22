/* cf-test
purpose = "A class with a mutable data member is not a structural type"
clauses = ["temp.param","temp.arg.nontype"]
mode = "diagnose"
code = "E.template.structural"
*/
struct X {
  mutable int n;
};
template <auto v> struct Tag {};
Tag<X{1}> t; // cf-fail
