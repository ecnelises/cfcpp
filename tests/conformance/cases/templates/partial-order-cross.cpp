/* cf-test
purpose = "Each pointer pattern fixes a different position so neither subsumes the other"
clauses = ["temp.spec.partial.order", "temp.deduct.type"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.type"]
*/
template<class...> struct Choose;
template<class A, class B, class... T> struct Choose<A **, B, T...> {};
template<class A, class B, class... T> struct Choose<A, B *, T...> {};
Choose<int **, int *> x; // cf-fail
