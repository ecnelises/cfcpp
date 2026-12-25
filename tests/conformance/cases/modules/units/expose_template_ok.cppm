export module expose_template_ok;
static constexpr int sk = 10;
export constexpr int k = 10;
export template <class T> T id(T x) { return x; }
export template <class T> struct Box {
  T value;
};
export template <class T> int use_sk(T x) { return x + sk; }
export inline int from_sk() { return use_sk(0); }
export template <class T> int add_const(T x) { return x + k; }
