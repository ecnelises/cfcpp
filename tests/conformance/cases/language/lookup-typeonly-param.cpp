/* cf-test
purpose = "Ignore the name of a function parameter in a template when resolving an unrelated type qualifier."
clauses = ["basic.lookup.qual", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Tag {
  static constexpr int n = 42;
};
using Key = Tag;
template<class T> int select(T Key) { return Key::n + Key; }
int main() { return select<int>(0); }
