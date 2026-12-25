export module semantic_template_bases;

export struct Base {
  int b = 10;
};

export struct EmptyBase {};

export template <class T> struct WithBase : Base {
  T v;
};

export template <class T> struct WrapBase : T {
  int tag = 2;
};

export template <class T, int N> struct DerivedPair : public EmptyBase,
                                                      public WithBase<T> {
  int tail[N];
};

export template <class T> class SecretBase : private Base {
public:
  T v;
};

export template <class T> struct VLeft : virtual Base {
  T x;
};

export template <class T> struct VRight : virtual Base {
  T y;
};

export template <class T> struct VDiamond : VLeft<T>, VRight<T> {
  int z = 0;
};
