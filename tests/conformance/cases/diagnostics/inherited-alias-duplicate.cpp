/* cf-test
purpose = "Two aliases of the same direct base cannot both introduce its constructors."
clauses = ["namespace.udecl", "class.inhctor.init", "class.qual"]
mode = "diagnose"
code = "E.ctor.duplicate"
*/
template<class T> struct Base { Base(int) {} };
template<class T> using Parent = Base<T>;
template<class T> struct D : Base<T> {
  using Parent<T>::Parent;
  using Base<T>::Base; // cf-fail
};
D<int> d(42);
