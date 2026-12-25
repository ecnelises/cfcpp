export module semantic_constrained_templates;

export template <class T>
  requires true
using Always = T;

export template <int N>
  requires(N > 0 && N <= 16)
using SmallBuf = int[N];

export template <class T, class... Ts>
  requires(sizeof(T) >= 4 && sizeof...(Ts) > 0)
using WideHead = T;

export template <class T, int N>
  requires(N > 0 && (sizeof(T) == 4 || sizeof(T) == 8))
struct Bounded {
  T data[N];
  int sum = N;
};

export template <class T>
  requires(sizeof(T) >= 4)
struct BigBox {
  T value;
};
