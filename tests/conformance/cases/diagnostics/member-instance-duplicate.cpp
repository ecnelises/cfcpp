/* cf-test
purpose = "A member function template specialization cannot have two explicit instantiation definitions."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
struct S {
  template<class T> int f(T n) { return n; }
};
template int S::f<int>(int);
template int S::f(int); // cf-fail
