/* cf-test
purpose = "An explicit global qualifier bypasses hiding by class members, including in nested classes."
clauses = ["basic.lookup.unqual", "basic.lookup.qual", "temp.res"]
mode = "run"
result = 42
*/
using Key = int;
template<class T> struct Box {
  int Key() { return 1; }
  struct Inner { ::Key data; };
  ::Key read(::Key value) { return value; }
};
int main() {
  Box<char>::Inner a{42};
  return Box<char>{}.read(a.data);
}
