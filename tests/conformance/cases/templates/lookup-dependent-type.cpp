/* cf-test
purpose = "A dependent base cannot hide the class template's type parameter at definition time."
clauses = ["temp.local", "class.member.lookup", "temp.dep.type"]
mode = "run"
result = 42
*/
struct Item { int value; };
template<class T> struct Base { using T2 = char; };
template<class T2> struct Derived : Base<T2> {
  int run() { T2 item{42}; return item.value; }
};
int main() { Derived<Item> d; return d.run(); }
