export module semantic_class_using_enum;

export enum class Mode { A = 20, B = 22 };

export struct Holder {
  using enum Mode;
  enum class Local { X = 10, Y = 32 };
  using enum Local;
  int init = static_cast<int>(A);
};

export template <class T> struct Tag {
  T v;
};

template <> struct Tag<int> {
  using enum Mode;
  int v = static_cast<int>(B);
};
