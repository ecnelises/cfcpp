/* cf-test
purpose = "Parse a concrete class specialization before the star of a member function pointer."
clauses = ["dcl.mptr"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
  T read() const { return value; }
};
int fun(int (Box<int>::*m)() const) { return 42; }
int main() { return fun(&Box<int>::read); }
