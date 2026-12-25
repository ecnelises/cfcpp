/* cf-test
purpose = "An outer constant and an inner constant retain distinct positions after exchanging names."
clauses = ["temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
template<int I> struct Box {
  template<int J> int get();
};
template<int J> template<int I> int Box<J>::get() { return J * 10 + I; }
int main() { return Box<4>{}.get<2>(); }
