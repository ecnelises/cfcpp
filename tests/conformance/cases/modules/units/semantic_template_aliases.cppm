export module semantic_template_aliases;

export template <class T, int N = 2> struct Container {
  using value_type = T;
  using pointer = T *;
  using array_type = T[N];
  T data[N];
};

export template <class T> struct Box {
  using value_type = T;
  T v;
};

export template <class T> class SecretAlias {
  using hidden_t = T;

public:
  using public_t = const T &;
  T v;
};
