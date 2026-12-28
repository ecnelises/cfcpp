/* cf-test
purpose = "Keep a trailing empty base inside its complete object and preserve its identity through an RTTI cross-cast."
clauses = ["intro.object", "expr.dynamic.cast", "class.derived"]
mode = "run"
result = 42
*/
struct Empty;
Empty *seen;
struct Empty {
  Empty() { seen = this; }
};
struct Head {
  virtual int value() const { return 20; }
};
struct Tail : Head, Empty {};
struct alignas(32) Wide : Head, Empty {};
struct Other {};
struct High : Other, Head, Empty {
  int value() const override { return 22; }
};
template<class T> bool plain() {
  T obj;
  Empty *part = &obj;
  using Word = decltype(sizeof(T));
  return part == seen &&
         reinterpret_cast<Word>(part) - reinterpret_cast<Word>(&obj) <
             sizeof(T);
}
int main() {
  if (!plain<Tail>() || !plain<Wide>() || !plain<High>())
    return 1;
  Tail t;
  Head *p = &t;
  auto q = dynamic_cast<Empty *>(p);
  if (q != static_cast<Empty *>(&t))
    return 2;
  High h;
  Head *r = &h;
  return p->value() + r->value();
}
