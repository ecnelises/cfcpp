/* cf-test
purpose = "Keep a repeated empty type distinct from every array element in a member or another direct base."
clauses = ["intro.object", "class.derived"]
mode = "run"
result = 42
*/
struct Empty {};
struct Payload {
  Empty copies[2];
  int value = 42;
};
struct First {
  virtual int read() = 0;
};
struct D : Empty, Payload, First {
  int read() override { return value; }
};
struct Array : First, Empty {
  Empty copies[2];
  int read() override { return 42; }
};
template<class T> int check(T &d) {
  Empty *p = &d;
  First *q = &d;
  if (p == &d.copies[0] || p == &d.copies[1])
    return 1;
  return q->read();
}
int main() {
  D d;
  Array a;
  if (check(d) != 42)
    return 2;
  return check(a);
}
