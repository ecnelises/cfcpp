export module semantic_sizeof_templates;

export struct Pair {
  int a;
  double b;
};

export template <class T> using Bytes = char[sizeof(T)];
export template <class T> using SelfArr = T[sizeof(T)];

export template <class T, int N = sizeof(T) + alignof(T)> struct Metrics {
  int size = sizeof(T);
  int align = alignof(T);
  int combined = N;
};
