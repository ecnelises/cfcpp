/* cf-test
purpose = "Naming a specialization through different aliases preserves the type when its definition arrives."
clauses = ["temp.inst", "temp.alias"]
mode = "run"
result = 42
*/
template<class T> struct Item;
template<class T> using Alias = Item<T>;
using A = Alias<int>;
Item<int> *p;
template<class U> struct Item { U value; };
int main() { A v{42}; p = &v; return p->value; }
