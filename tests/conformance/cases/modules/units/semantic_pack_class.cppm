export module semantic_pack_class;

export template <class... Ts> struct PackInfo {
  int count = sizeof...(Ts);
  int buf[sizeof...(Ts) + 1];
};

export template <class Head, class... Tail> struct Split {
  Head head;
  int tail = sizeof...(Tail);
};

export template <int... Ns> struct IntCount {
  int n = sizeof...(Ns);
};
