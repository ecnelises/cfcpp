/* cf-test
purpose = "Preserve declaration order for initialization and reverse it for destruction when a later base supplies the dispatch table."
clauses = ["class.base.init", "class.dtor", "expr.dynamic.cast"]
mode = "run"
result = 42
*/
int sequence;
int push(int n) {
  sequence = sequence * 10 + n;
  return n;
}
struct Data {
  int number = push(1);
  ~Data() { push(6); }
};
struct Marker {
  Marker() { push(2); }
  ~Marker() { push(5); }
};
struct Interface {
  Interface() { push(3); }
  ~Interface() { push(4); }
  virtual int get() const = 0;
};
struct Item : Data, Marker, Interface {
  int get() const override { return number + 41; }
};
int main() {
  {
    Item object;
    Interface *p = &object;
    if (sequence != 123 || p->get() != 42 ||
        dynamic_cast<Data *>(p) != static_cast<Data *>(&object))
      return 1;
  }
  return sequence == 123456 ? 42 : 2;
}
