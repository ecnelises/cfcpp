/* cf-test
purpose = "Explicitly instantiate a member function template of a concrete class template specialization."
clauses = ["temp.explicit", "temp.mem", "temp.deduct.decl"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T x;
  template<class U> T add(U n) { return x + n; }
};
template int Box<int>::add<short>(short);
int main() { return Box<int>{40}.add<short>(2); }
