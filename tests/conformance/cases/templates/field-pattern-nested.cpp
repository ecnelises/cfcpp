/* cf-test
purpose = "A by-value field can name a bound specialization whose definition is available at completion."
clauses = ["temp.inst", "temp.point"]
mode = "run"
result = 42
*/
template<class T> struct Item;
template<class T> struct Payload { Item<T> item; };
template<class Value> struct Item { Value value; };
int main() {
  Payload<int> p{{42}};
  return p.item.value;
}
