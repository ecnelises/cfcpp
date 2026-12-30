/* cf-test
purpose = "Diagnose an invalid constructor initializer at instantiation."
clauses = ["temp.inst", "class.base.init"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct Holder {
  int n;
  template<class T> Holder(T *) : n(T::value) {} // cf-fail
};
struct Container {
  struct Key;
  inline static int n = Holder((Key *)0).n;
};
int main() { return Container::n; }
