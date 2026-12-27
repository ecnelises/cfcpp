/* cf-test
purpose = "An abbreviated member of a class template can be defined using a renamed enclosing parameter."
clauses = ["dcl.fct", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> struct Counter {
  T base;
  int add(auto);
};
template<class U> int Counter<U>::add(auto x) { return base + x; }
int main() { return Counter<int>{40}.add(2); }
