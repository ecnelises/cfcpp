export module semantic_template_statics;

export template <class T, int N = 1> struct Traits {
  using value_type = T;
  static constexpr int count = N;
  static constexpr unsigned long bytes = sizeof(T) * N;
  static constexpr bool wide = sizeof(T) >= 4;
  T data[N];
};

export template <class T, class... Ts> struct PackMeta {
  static constexpr unsigned long arity = 1 + sizeof...(Ts);
  T head;
};

export template <class T> class HiddenConst {
  static constexpr int secret = 99;

public:
  static constexpr int pub = 42;
  T v;
};
