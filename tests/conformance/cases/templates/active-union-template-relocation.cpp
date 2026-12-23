/* cf-test
purpose = "Retain union member identity in a class template argument that contains a pointer"
clauses = ["temp.type","class.union"]
mode = "run"
result = 42
hosted = false
*/
union U {
  int a;
  int b;
};
constexpr U u{.a = 42};
struct Key {
  const int *p;
};
template <Key v> const Key *id() { return &v; }
int main() { return id<Key{&u.a}>() != id<Key{&u.b}>() ? 42 : 0; }
