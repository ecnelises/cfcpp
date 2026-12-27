/* cf-test
purpose = "An explicit instantiation can follow an out-of-class definition of a member function template."
clauses = ["temp.explicit", "temp.mem", "temp.deduct.decl"]
mode = "run"
result = 42
*/
struct Box {
  template<class T> int get(T v) const;
};
template<class T> int Box::get(T v) const { return v; }
template int Box::get(int) const;
int main() { return Box{}.get(42); }
