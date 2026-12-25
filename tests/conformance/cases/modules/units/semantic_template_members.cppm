export module semantic_template_members;

export struct EmptyTag {};

export template <class T, int N> struct BitPack {
  T lo : N;
  T hi : 8 - N;
};

export template <class T, int A> struct AlignedBox {
  alignas(A) T val;
};

export template <class E, class T> struct Compressed {
  [[no_unique_address]] E tag;
  T value;
};

export template <class T> class AccessBox {
public:
  T pub;

private:
  int priv = 0;
};
