export module interop.definition;
export namespace packet {
enum class Mode { read = 1 };
struct Word {
  int n;
  int get() const;
  static int bias;
};
template<class T> struct Payload {
  T value;
};
struct Outer {
  struct Tag {
    int n;
  };
};
int add(Word w, Payload<int> p, Mode m, Outer::Tag tag) {
  return w.get() + p.value + int(m) + tag.n;
}
} // namespace packet
namespace packet {
int Word::bias = 2;
int Word::get() const { return n + bias; }
} // namespace packet
export extern "C++" int extract(packet::Word w) { return w.n; }
