/* cf-test
purpose = "An inherited type name in a fixed base precedes a class template parameter."
clauses = ["temp.local", "class.member.lookup", "temp.dep.type"]
mode = "run"
result = 42
*/
struct Item { int value; };
struct Base { using T = Item; };
template<class T> struct Derived : Base {
  int run() { T item{42}; return item.value; }
};
int main() { Derived<char> d; return d.run(); }
