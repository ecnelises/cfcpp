/* cf-test
purpose = "Stop lifetime extension across multiple levels of braced subaggregates."
clauses = ["class.temporary", "dcl.init.aggr"]
mode = "run"
result = 42
*/
int order;
struct Item {
  int n;
  ~Item() { order = order * 10 + n; }
};
struct Link {
  Item const &v;
};
struct Box {
  Link first;
};
struct More {
  Box b;
};
int main() {
  {
    More obj(Box{Link{Item{1}}});
    if (order != 1)
      return 1;
  }
  return order == 1 ? 42 : 2;
}
